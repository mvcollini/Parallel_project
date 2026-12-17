//
// Created by Maria Vittoria on 16/12/2026.
//

#include "morphology.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace morph {

    namespace {

        // Common implementation for erosion and dilation.
        void extremaFilter(
                const cv::Mat& src,
                cv::Mat& dst,
                int kernelSize,
                bool isErosion
        ) {

            // Validate input
            if (src.empty()) {
                throw std::invalid_argument("Empty input image");
            }

            if (src.type() != CV_8UC1) {
                throw std::invalid_argument(
                        "Input must be an 8-bit grayscale image"
                );
            }

            if (kernelSize <= 0 || kernelSize % 2 == 0) {
                throw std::invalid_argument(
                        "Kernel size must be a positive odd number"
                );
            }

            if (src.data == dst.data) {
                throw std::invalid_argument(
                        "Input and output must be different matrices"
                );
            }

            dst.create(src.size(), src.type());

            const int radius = kernelSize / 2;

            // Sequential pixel-level processing
            for (int y = 0; y < src.rows; y++) {

                uint8_t* outputRow = dst.ptr<uint8_t>(y);

                const int yStart = std::max(0, y - radius);
                const int yEnd = std::min(
                        src.rows - 1, y + radius
                );

                for (int x = 0; x < src.cols; x++) {

                    // Neutral initial value
                    uint8_t value = isErosion ? 255 : 0;

                    const int xStart = std::max(0, x - radius);
                    const int xEnd = std::min(
                            src.cols - 1, x + radius
                    );

                    // Sliding window
                    for (int ky = yStart; ky <= yEnd; ky++) {

                        const uint8_t* inputRow =
                                src.ptr<uint8_t>(ky);

                        for (int kx = xStart; kx <= xEnd; kx++) {

                            if (isErosion) {
                                value = std::min(
                                        value, inputRow[kx]
                                );
                            }
                            else {
                                value = std::max(
                                        value, inputRow[kx]
                                );
                            }
                        }
                    }

                    outputRow[x] = value;
                }
            }
        }

    }

// EROSION
    void erosion(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    ) {
        extremaFilter(src, dst, kernelSize, true);
    }

// DILATION
    void dilation(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    ) {
        extremaFilter(src, dst, kernelSize, false);
    }

// OPENING = EROSION + DILATION
    void opening(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    ) {
        cv::Mat temp;

        erosion(src, temp, kernelSize);
        dilation(temp, dst, kernelSize);
    }

// CLOSING = DILATION + EROSION
    void closing(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    ) {
        cv::Mat temp;

        dilation(src, temp, kernelSize);
        erosion(temp, dst, kernelSize);
    }

}
