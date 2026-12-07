#include <iostream>

#include <opencv2/opencv.hpp>

#include "greet.h"

int main() {
    std::cout << greet("zzx") << std::endl;
    std::cout << "OpenCV version: " << CV_VERSION << std::endl;

    cv::Mat img(200, 320, CV_8UC3, cv::Scalar(30, 30, 30));
    cv::putText(img, "CMake OK", cv::Point(40, 110),
                cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 200, 255), 2);
    cv::imwrite("out.jpg", img);

    std::cout << "saved out.jpg " << img.cols << "x" << img.rows << std::endl;
    return 0;
}





