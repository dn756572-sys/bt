cmake_minimum_required(VERSION 3.10)
project(UniversityClassroom)

set(CMAKE_CXX_STANDARD 17)

# Tìm OpenGL
find_package(OpenGL REQUIRED)

# Include directories
include_directories(${OPENGL_INCLUDE_DIR})
include_directories("C:/OpenGL/GLFW/include")
include_directories("C:/OpenGL/GLEW/include")
include_directories("C:/OpenGL/GLM")

# File nguồn
set(SOURCES UniversityClassroom.cpp)

# Tạo executable
add_executable(UniversityClassroom ${SOURCES})

# Link libraries
target_link_libraries(UniversityClassroom ${OPENGL_LIBRARIES})
target_link_libraries(UniversityClassroom glfw3)
target_link_libraries(UniversityClassroom glew32s)

# Copy DLL sau khi build
add_custom_command(TARGET UniversityClassroom POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/OpenGL/GLEW/bin/Release/x64/glew32.dll"
        $<TARGET_FILE_DIR:UniversityClassroom>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/OpenGL/GLFW/lib-vc2022/glfw3.dll"
        $<TARGET_FILE_DIR:UniversityClassroom>
)