@echo off
echo Building University Classroom Simulation...

REM Set up Visual Studio 2022 environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

REM Create build directory
if not exist "build" mkdir build
cd build

REM Configure with CMake
cmake .. -G "Visual Studio 17 2022" -A x64

REM Build in Release mode
cmake --build . --config Release

REM Copy DLL files
xcopy /y "C:\OpenGL\GLEW\bin\Release\x64\glew32.dll" "Release\"
xcopy /y "C:\OpenGL\GLFW\lib-vc2022\glfw3.dll" "Release\"

echo Build completed! Check build\Release\ folder.
pause