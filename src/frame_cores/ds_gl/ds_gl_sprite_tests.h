// Copyright 2026 AzaharVR contributors
// Licensed under GPLv3 or any later version
// Refer to the license.txt file included.

// TEST BUILD ONLY: melonDS's sprite programs in several ways, to find out which of their parts the
// VIVE XR Elite's driver gets wrong.

#pragma once

#include <regex>
#include <string>

#include "ds_gl_sprites.h"

namespace DsGl {

enum SpriteTest : int {
    kSpritesOwn = 0,      ///< melonDS's
    kSpritesPosition = 2, ///< both by position (the fix)
    kSpritesVertex = 3,   ///< the same, the sprite's data from the vertex shader
    kSpritesAtlas = 4,    ///< the atlas alone by position
    kSpritesDraw = 5,     ///< the drawing alone by position
    kSpritesFlip = 6,     ///< melonDS's, but for the flip: a number, no choice by bool
    kSpritesShowDraw = 7, ///< melonDS's: the place in the sprite as red and green, turned as blue
    kSpritesShowAtlas = 8, ///< the atlas's place as red and green, drawn by position
};

inline int g_sprite_test = kSpritesPosition;

inline void ReplaceAll(std::string& s, const std::string& from, const std::string& to) {
    for (size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) {
        s.replace(at, from.size(), to);
    }
}

inline void SpritesForTest(std::string& vs, std::string& fs, int test) {
    const bool atlas = fs.find("usampler2D VRAMTex") != std::string::npos &&
                       fs.find("sOAM") != std::string::npos;
    const bool draw = fs.find("uniform sampler2D SpriteTex") != std::string::npos;
    if (atlas) {
        if (test == kSpritesPosition || test == kSpritesVertex || test == kSpritesAtlas) {
            PositionSpriteAtlas(fs);
        } else if (test == kSpritesShowAtlas) {
            ReplaceAll(fs, "    oColor = GetSpritePixel(fSpriteIndex, ivec2(fTexcoord));\n",
                       "    vec4 own = GetSpritePixel(fSpriteIndex, ivec2(fTexcoord));\n"
                       "    oColor = vec4(fTexcoord / vec2(uOAM[fSpriteIndex].Size), own.b, 1.0);\n");
        }
    }
    if (!draw) {
        return;
    }
    if (test == kSpritesPosition || test == kSpritesVertex || test == kSpritesDraw ||
        test == kSpritesShowAtlas) {
        PositionSprites(vs, fs);
    }
    if (test == kSpritesFlip) {
        ReplaceAll(vs, "    bvec2 Flip;\n", "    ivec2 Flip;\n");
        ReplaceAll(fs, "    bvec2 Flip;\n", "    ivec2 Flip;\n");
        ReplaceAll(vs, "mix(tmp, (sprsize - tmp), uOAM[vSpriteIndex].Flip)",
                   "tmp + vec2(uOAM[vSpriteIndex].Flip) * (sprsize - 2.0 * tmp)");
    }
    if (test == kSpritesShowDraw) {
        ReplaceAll(fs, "    oColor = col;\n    oFlags = flags;\n}",
                   "    oColor = vec4(coord / vec2(uOAM[fSpriteIndex].Size),\n"
                   "                  uOAM[fSpriteIndex].Rotscale != -1 ? 1.0 : 0.0, 1.0);\n"
                   "    oFlags = flags;\n}");
    }
    if (test == kSpritesVertex) {
        const std::string outs = "flat DIR vec4 dsgl_Place;\nflat DIR vec4 dsgl_Bound;\n"
                                 "flat DIR vec4 dsgl_Turn;\nflat DIR ivec4 dsgl_A;\n"
                                 "flat DIR ivec4 dsgl_B;\n";
        std::string out = outs, in = outs;
        ReplaceAll(out, "DIR", "out");
        ReplaceAll(in, "DIR", "in");
        ReplaceAll(vs, "void main()", out + "\nvoid main()");
        ReplaceAll(vs, "    fSpriteIndex = vSpriteIndex;\n",
                   R"(    fSpriteIndex = vSpriteIndex;
    dsgl_Place = vec4(uOAM[vSpriteIndex].Position, uOAM[vSpriteIndex].Size);
    dsgl_Bound = vec4(vec2(uOAM[vSpriteIndex].BoundSize), vec2(uOAM[vSpriteIndex].Flip));
    dsgl_Turn = vec4(uRotscale[clamp(uOAM[vSpriteIndex].Rotscale, 0, 31)]) / 256.0;
    dsgl_A = ivec4(uOAM[vSpriteIndex].OBJMode, uOAM[vSpriteIndex].Type,
                   uOAM[vSpriteIndex].PalOffset, uOAM[vSpriteIndex].TileOffset);
    dsgl_B = ivec4(uOAM[vSpriteIndex].TileStride, uOAM[vSpriteIndex].Rotscale,
                   uOAM[vSpriteIndex].BGPrio, int(uOAM[vSpriteIndex].Mosaic));
)");
        const std::string s = "uOAM[fSpriteIndex].";
        ReplaceAll(fs, "vec4(uRotscale[clamp(rotscale_index, 0, 31)]) / 256.0", "dsgl_Turn");
        ReplaceAll(fs, s + "Position", "dsgl_Place.xy");
        ReplaceAll(fs, s + "Size", "dsgl_Place.zw");
        ReplaceAll(fs, s + "BoundSize", "dsgl_Bound.xy");
        ReplaceAll(fs, s + "Flip", "dsgl_Bound.zw");
        ReplaceAll(fs, s + "OBJMode", "dsgl_A.x");
        ReplaceAll(fs, s + "Type", "dsgl_A.y");
        ReplaceAll(fs, s + "PalOffset", "dsgl_A.z");
        ReplaceAll(fs, s + "TileOffset", "dsgl_A.w");
        ReplaceAll(fs, s + "TileStride", "dsgl_B.x");
        ReplaceAll(fs, s + "Rotscale", "dsgl_B.y");
        ReplaceAll(fs, s + "BGPrio", "dsgl_B.z");
        ReplaceAll(fs, s + "Mosaic", "(dsgl_B.w != 0)");
        ReplaceAll(fs, "uniform float dsgl_Scale;\n", "uniform float dsgl_Scale;\n" + in);
    }
}

} // namespace DsGl
