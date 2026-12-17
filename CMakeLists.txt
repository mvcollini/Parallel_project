
cmake_minimum_required(VERSION 3.20)

project(MorphologicalProcessing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenCV
set(OpenCV_DIR
        "/opt/homebrew/opt/opencv@4/lib/cmake/opencv4"
        )

find_package(OpenCV 4 REQUIRED
        COMPONENTS core imgcodecs imgproc
        )

# OpenMP - Apple Clang + libomp
set(LIBOMP_DIR "/opt/homebrew/opt/libomp")

add_executable(MorphologicalProcessing
        main.cpp
        morphology.cpp
        )

target_include_directories(MorphologicalProcessing PRIVATE
        ${OpenCV_INCLUDE_DIRS}
        "${LIBOMP_DIR}/include"
        )

target_compile_options(MorphologicalProcessing PRIVATE
        -Xpreprocessor -fopenmp
        )

target_link_libraries(MorphologicalProcessing PRIVATE
        ${OpenCV_LIBS}
        "${LIBOMP_DIR}/lib/libomp.dylib"
        )

set_target_properties(MorphologicalProcessing PROPERTIES
        BUILD_RPATH "${LIBOMP_DIR}/lib"
        )
