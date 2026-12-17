//
// Created by Maria Vittoria on 16/12/2026.
//

#ifndef MORPHOLOGICALPROCESSING_MORPHOLOGY_H
#define MORPHOLOGICALPROCESSING_MORPHOLOGY_H

#endif //MORPHOLOGICALPROCESSING_MORPHOLOGY_H

#pragma once

#include <opencv2/core.hpp>

namespace morph {

    void erosion(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    );

    void dilation(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    );

    void opening(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    );

    void closing(
            const cv::Mat& src,
            cv::Mat& dst,
            int kernelSize
    );

}
