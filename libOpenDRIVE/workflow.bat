:: -------------------Old Way-------------------

::cd build
::cmake .. && cmake --build . --target ALL_BUILD --config Release

:: -------------------New Way-------------------
mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
mingw32-make
