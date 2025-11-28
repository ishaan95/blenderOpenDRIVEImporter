

:: -------------------Old Way-------------------
::cd libOpenDRIVE
::"build/Release/test-xodr" junction.xodr
::copy "junction.xodr" "../../carla/Import/"
::cd ..
::blender --python import.py -- "output/lanes.obj" "output/roadmarkings.obj" "junction.fbx"
::copy "junction.fbx" "../carla/Import/"

:: -------------------New Way-------------------
cd libOpenDRIVE
"build/test-xodr" "xodr/juction.xodr"

