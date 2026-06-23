/**
 * C++ ONNX Runtime 推理工具
 * 编译: 需安装 ONNX Runtime SDK 和 OpenCV
 * 输出: <<<JSON_START>>>{...}<<<JSON_END>>> 格式
 *
 * 当前为骨架实现 - 完整推理需 ONNX Runtime 和 OpenCV
 */
#include <iostream>
#include <string>
#include <chrono>
// #include <onnxruntime_cxx_api.h>
// #include <opencv2/opencv.hpp>

#define JSON_START "<<<JSON_START>>>"
#define JSON_END   "<<<JSON_END>>>"

int main(int argc, char *argv[])
{
    std::string imagePath;
    std::string modelPath;
    double confidence = 0.25;
    double iou = 0.45;

    // 参数解析
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--image" && i + 1 < argc) imagePath = argv[++i];
        else if (arg == "--model" && i + 1 < argc) modelPath = argv[++i];
        else if (arg == "--conf" && i + 1 < argc) confidence = std::stod(argv[++i]);
        else if (arg == "--iou" && i + 1 < argc) iou = std::stod(argv[++i]);
    }

    if (imagePath.empty() || modelPath.empty()) {
        std::cerr << "Usage: infer_cpp --model <onnx> --image <img> [--conf 0.25] [--iou 0.45]" << std::endl;
        return 1;
    }

    // TODO: 加载 ONNX 模型 + 预处理 + 推理 + 后处理
    // 当前输出空结果骨架
    std::cout << JSON_START << std::endl;
    std::cout << R"({"detections":[],"count":0,"annotated_image":"","time_ms":0})" << std::endl;
    std::cout << JSON_END << std::endl;

    return 0;
}
