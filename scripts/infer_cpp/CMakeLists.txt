cmake_minimum_required(VERSION 3.16)
project(InferCpp VERSION 0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 需要安装 ONNX Runtime SDK
# find_package(onnxruntime REQUIRED)
# find_package(OpenCV REQUIRED)

add_executable(infer_cpp infer_cpp.cpp)
# target_link_libraries(infer_cpp PRIVATE onnxruntime::onnxruntime opencv_core opencv_imgproc)
