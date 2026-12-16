# Android build notes

This document tracks the first Android prototype path for GTA Vision City.

## Current status

- The repository contains the Unreal Engine 5 C++ project foundation.
- The project input configuration now requests Unreal Engine's built-in virtual touch interface.
- This is not a finished mobile game. There is no APK in the repository, and no Android build has been compiled or device-tested yet.
- The playable city, vehicle system, missions, art, sound, and mobile performance work are still outstanding.

## What is needed to create an APK

1. Install a compatible Unreal Engine 5 release on a Windows or macOS development computer.
2. Install the Android toolchain required by that exact UE5 release (Android Studio/SDK, NDK, and Java versions specified by Epic's setup guide).
3. Open `VisionCity.uproject` in Unreal Editor and allow the C++ project to compile.
4. Create a test level with a floor, lighting, a PlayerStart, and the Vision City character as the default pawn.
5. In Project Settings, enable Android support and configure the package name, orientation, minimum SDK, signing, and texture formats.
6. Package the project for Android (start with Development build for testing).
7. Install the generated APK on a real Android phone and test touch controls, frame rate, memory use, and screen scaling.

## First prototype controls

The project enables Unreal's built-in virtual touch interface in `Config/DefaultInput.ini`. The character currently binds the movement axes and jump action in C++. Verify the actual on-screen layout in the target UE5 version and adjust the touch-interface asset/mappings in the editor if needed.

## Important

Do not share an APK download link until a real Android package has been built and tested. A GitHub source-code link is not an installable game.
