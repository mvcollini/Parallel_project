
#include <omp.h>
#include <iostream>
#include <filesystem>
#include <string>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "morphology.h"

namespace fs = std::filesystem;

// Compare two images pixel by pixel
bool sameImages(
        const cv::Mat& a,
        const cv::Mat& b
) {
    cv::Mat difference;

    cv::compare(a, b, difference, cv::CMP_NE);

    return cv::countNonZero(difference) == 0;
}
int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout
                << "Usage: MorphologicalProcessing "
                << "<image_path> [kernel_size]\n";

        return 1;
    }

    const std::string imagePath = argv[1];

    int kernelSize = 3;

    if (argc >= 3) {
        kernelSize = std::stoi(argv[2]);
    }

    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        std::cerr << "Kernel must be positive and odd.\n";
        return 1;
    }

    // Load image in grayscale
    cv::Mat input = cv::imread(
            imagePath,
            cv::IMREAD_GRAYSCALE
    );

    if (input.empty()) {
        std::cerr << "Cannot load image: "
                  << imagePath << '\n';

        return 1;
    }

    // Output matrices
    cv::Mat eroded;
    cv::Mat dilated;
    cv::Mat opened;
    cv::Mat closed;

    // Sequential morphological operations
    morph::erosion(input, eroded, kernelSize);

    morph::dilation(input, dilated, kernelSize);

    morph::opening(input, opened, kernelSize);

    morph::closing(input, closed, kernelSize);

    // Create output directory
    fs::create_directories("results");

    const std::string suffix =
            "_" + std::to_string(kernelSize) + "x" +
            std::to_string(kernelSize) + ".png";

    cv::imwrite(
            "results/erosion" + suffix, eroded
    );

    cv::imwrite(
            "results/dilation" + suffix, dilated
    );

    cv::imwrite(
            "results/opening" + suffix, opened
    );

    cv::imwrite(
            "results/closing" + suffix, closed
    );

    //Reference validation using OpenCV functions
    //This is ONLY for correctness, not benchmarking.
    cv::Mat kernel = cv::getStructuringElement(
            cv::MORPH_RECT,
            cv::Size(kernelSize, kernelSize)
    );

    cv::Mat refErosion;
    cv::Mat refDilation;
    cv::Mat refOpening;
    cv::Mat refClosing;

    cv::erode(input, refErosion, kernel);
    cv::dilate(input, refDilation, kernel);

    cv::morphologyEx(
            input, refOpening, cv::MORPH_OPEN, kernel
    );

    cv::morphologyEx(
            input, refClosing, cv::MORPH_CLOSE, kernel
    );

    bool correct =
            sameImages(eroded, refErosion) &&
            sameImages(dilated, refDilation) &&
            sameImages(opened, refOpening) &&
            sameImages(closed, refClosing);

    std::cout << "\nImage: "
              << input.cols << " x " << input.rows
              << '\n';

    std::cout << "Kernel: "
              << kernelSize << " x " << kernelSize
              << '\n';

    std::cout << "Sequential operations completed.\n";

    std::cout << "Validation against OpenCV: "
              << (correct ? "PASSED" : "FAILED")
              << '\n';

    std::cout << "Results saved in ./results/\n";

    return correct ? 0 : 2;
}
