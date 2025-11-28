# libOpenDRIVE

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.7771708.svg)](https://doi.org/10.5281/zenodo.7771708)


libOpenDRIVE is a **lightweight, dependency-free, fast C++ library** providing OpenDRIVE file parsing and 3D model generation. 

It's small and can be easily integrated in other projects. A core function is the parsing of OpenDRIVE files and the generation of 3D models. The library targets OpenDRIVE version 1.4.

## System Requirements (2025)

| Component | Version | Notes |
|----------|---------|------|
| **CMake** | 4.2.0-rc2 | Required for building |
| **MinGW** (MSYS2) | g++ 9.2.0 | Used instead of original compiler |

Check MinGW version:
```bash
g++ --version
```

Example output:
```
g++ (Rev2, Built by MSYS2 project) 9.2.0
```

---

## Build Instructions

### Manual Build

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
mingw32-make
```

---

### Build Using Provided Script

Simply run:

```bash
workflow.bat
```

---

## Test Executable

After building, verify the parser using:

```bash
./build test.xodr
```

