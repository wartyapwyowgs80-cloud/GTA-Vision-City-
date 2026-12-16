# Getting started

## Requirements
- Unreal Engine 5 installed through the Epic Games Launcher.
- A supported C++ toolchain for your operating system (for Windows, Visual Studio 2022 with the Desktop development with C++ workload and the components required by your UE5 release).

## Open the project
1. Clone this repository.
2. Open `VisionCity.uproject` with Unreal Engine 5.
3. If prompted, allow Unreal Engine to build the `VisionCity` C++ module.
4. Open or create a level in the editor and set it as the project startup map.
5. Add a `PlayerStart` to the level, then press Play.

The repository currently provides the C++ project foundation and player controller. A finished city level and art assets have not been added yet.

## Prototype controls
- W / S — move forward / backward
- A / D — move left / right
- Mouse — rotate camera
- Space — jump

## Notes
The project descriptor intentionally leaves the engine association unset so the local Unreal Engine installation can select the compatible UE5 version. Generated IDE files, binaries, caches, and intermediate build products should not be committed.
