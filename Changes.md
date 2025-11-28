# An OpenDRIVE static scenario file importer for Blender
Import OpenDRIVE roads into Blender as 3D meshes. This repository is based on the [libOpenDRIVE](https://github.com/grepthat/libOpenDRIVE). 

# OpenDRIVE C++ Library & Python Workflow Guide

This project provides a C++ library for working with ASAM OpenDRIVE (`.xodr`) files. It also includes Python scripts for generating `.xodr` files and converting them to `.obj` for Blender.

## System Requirements

| Component | Version | Notes |
|-----------|---------|------|
| CMake | 4.2.0-rc2 | Required for building with MinGW |
| MinGW / GCC (g++) | 9.2.0 | Used instead of original compiler |
| Python | 3.8.0 | Required for `scenariogeneration==0.9.1` |
| pip | Latest compatible | For installing Python packages |

## Step 1 — Python Environment

1. Install Python 3.8.0: https://www.python.org/downloads/release/python-380/
2. Install the compatible version of `scenariogeneration`:

```bash
py -3.8 -m pip install scenariogeneration==0.9.1
```

Note: Version 0.9.1 is required because newer versions do not have the attribute `STD_ROADMARK_BROKEN`.

3. Verify installation:

```python
from scenariogeneration import xodr
print(hasattr(xodr, "STD_ROADMARK_BROKEN"))
print(dir(xodr))
```

If the first print shows `True`, the setup is correct.

## Step 2 — Generate `.xodr` File

Run the script:

```bash
py -3.8 odrgen.py
```

This generates: `libOpenDrive/junction.xodr`

Alternatively, you can place any `.xodr` file directly inside the `libOpenDrive` directory.

## Step 3 — Build the C++ Library

Manual Build:

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
mingw32-make
```

Automated Build:

```bash
workflow.bat
```

After building, a static/shared library is generated inside `build/`, along with the test executable `test-xodr.exe`.

## Step 4 — Compilation Issues & Fixes

Issue 1 — Mismatched Source Versions:

- The fork from ishaan95 was outdated (last update 2 years ago)
- The main repo `libOpenDRIVE` was updated recently
- Resulted in compilation mismatches

Issue 2 — C++ Standard Version:

- Errors indicated the compiler standard needed to be updated to C++17
- Update the `CMAKE_CXX_STANDARD` inside `CMakeLists.txt` from 14 to 17

Issue 3 — Missing `pugixml.hpp` inside `CMakeLists.txt`:

- The XML parser plugin was not found correctly
- Ensure `CMakeLists.txt` properly includes the header by replacing:

```cmake
include_directories(include)
```

with:

```cmake
include_directories(
    include
    thirdparty
    thirdparty/pugixml
)
```

Issue 4 — Missing `RoadSignal.cpp` inside `CMakeLists.txt`:

- Ensure `CMakeLists.txt` properly includes the cpp source file inside add_library by replacing:

```cmake
add_library(OpenDrive SHARED
    src/Geometries/Arc.cpp
    src/Geometries/CubicSpline.cpp
    src/Geometries/Line.cpp
    src/Geometries/ParamPoly3.cpp
    src/Geometries/RoadGeometry.cpp
    src/Geometries/Spiral.cpp
    src/Geometries/Spiral/odrSpiral.cpp
    src/Junction.cpp
    src/Lane.cpp
    src/LaneSection.cpp
    src/Mesh.cpp
    src/OpenDriveMap.cpp
    src/RefLine.cpp
    src/Road.cpp
    src/RoadMark.cpp
    src/RoadNetworkMesh.cpp
    src/RoadObject.cpp
    src/RoutingGraph.cpp
    thirdparty/pugixml/pugixml.cpp
)
```

with:

```cmake
add_library(OpenDrive SHARED
    src/Geometries/Arc.cpp
    src/Geometries/CubicSpline.cpp
    src/Geometries/Line.cpp
    src/Geometries/ParamPoly3.cpp
    src/Geometries/RoadGeometry.cpp
    src/Geometries/Spiral.cpp
    src/Geometries/Spiral/odrSpiral.cpp
    src/Junction.cpp
    src/Lane.cpp
    src/LaneSection.cpp
    src/Mesh.cpp
    src/OpenDriveMap.cpp
    src/RefLine.cpp
    src/Road.cpp
    src/RoadMark.cpp
    src/RoadNetworkMesh.cpp
    src/RoadObject.cpp
    src/RoadSignal.cpp 
    src/RoutingGraph.cpp
    thirdparty/pugixml/pugixml.cpp
)
```

## Step 5 — Generate `.obj` Files for Blender

- `genobj.bat` was originally intended to convert `.xodr` → `.obj`
- Original script did not fully automate the process
- `genobj.bat` was modified to fix it (Old and New way are included in it)

Notes on `genobj.bat`:
- Remove CARLA-related lines (lines 3, 4, 6) if not used
- The executable is `test-xodr.exe` with `.dll` in `build/`
- No `Release` folder, references removed
- Output `.obj` files are saved in `output/` folder

## Step 6 — Test the Executable

Run the test program with any `.xodr` file:

```bash
./build/test-xodr path/to/file.xodr
```
