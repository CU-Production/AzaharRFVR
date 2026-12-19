# PICO Space Pro (experimental)

The `pico` flavor builds a standalone arm64 OpenXR APK. It uses the same Qt
frontend and Vulkan renderer as the Quest and XR Elite flavors. The APK ID is
`org.azaharvr.pico`; it does not replace the Quest APK or Azahar RF. The
standalone updater is disabled for this flavor.

Use the Linux build host from the existing Android workflow (WSL2 also works on
Windows). Install the Linux host and Android arm64 Qt 6.12.0 kits with Qt
Multimedia, Linux NDK r28c, SDK Platform 34, Build Tools 35.0.0, JDK 17, CMake,
Ninja, and the unpacked Khronos OpenXR Android loader 1.1.65. Use Linux-host
NDK and build tools in WSL; the Windows ADB can still handle USB deployment.

With `QT_ANDROID_ROOT`, `QT_HOST_PATH`, `ANDROID_SDK_ROOT`, `ANDROID_NDK_ROOT`,
and `OPENXR_ANDROID_DIR` set as in the other standalone builds:

```sh
export AZAHAR_ANDROID_FLAVOR=pico
android/configure.sh
cmake --build "${AZAHAR_QUEST_BUILD_DIR:-/tmp/azahar-pico-build}" --target azahar_quest
android/build-apk.sh
```

In the terminal that can see the authorized USB device, install and launch
`azahar-vr-pico.apk`. On Windows, use the Windows ADB from `platform-tools`:

```powershell
adb devices -l
adb install -r .\azahar-vr-pico.apk
adb shell am start -n org.azaharvr.pico/org.azaharvr.quest.AzaharVrActivity
```

Complete any safety boundary or controller prompts in the headset. Use
`adb logcat -s CitraNative AzaharQuest OpenXR-Loader AndroidRuntime` to verify
startup; Android reporting that the Activity started does not verify an OpenXR
session. The app can start with app-specific storage; grant All Files Access in
the headset settings if you want to use `/sdcard/AzaharVR/roms`.

The first target is the Full Space VR menu and stereoscopic 3DS output.
The build uses the Khronos loader rather than bundling the PICO SDK loader.
The ByteDance controller profiles are suggested when the runtime exposes
`XR_BD_controller_interaction` or `XR_BD_ultra_controller_interaction`;
the simple controller fallback only covers
pointing, selection and menu. PICO-specific passthrough and controller-free
gameplay are not part of this port.
