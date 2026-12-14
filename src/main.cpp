
#include <iostream>
#include <filesystem>
#include <chrono>
#include <opencv2/opencv.hpp>
#include <opencv2/calib3d.hpp>

int main()
{
    std::cout << "SGBM Project" << std::endl;

    // 1. Load stereo images
    cv::Mat leftImage = cv::imread("data/aloeL.jpg");
    cv::Mat rightImage = cv::imread("data/aloeR.jpg");

    if (leftImage.empty() || rightImage.empty())
    {
        std::cerr << "Error: Could not load stereo images."
                  << std::endl;
        return 1;
    }

    // 2. Display image dimensions
    std::cout << "Left image: "
              << leftImage.cols << " x "
              << leftImage.rows << std::endl;

    std::cout << "Right image: "
              << rightImage.cols << " x "
              << rightImage.rows << std::endl;

    // 3. Check image dimensions
    if (leftImage.size() != rightImage.size())
    {
        std::cerr << "Error: Image dimensions do not match."
                  << std::endl;
        return 1;
    }

    // 4. Convert images to grayscale
    cv::Mat leftGray;
    cv::Mat rightGray;

    cv::cvtColor(leftImage, leftGray, cv::COLOR_BGR2GRAY);
    cv::cvtColor(rightImage, rightGray, cv::COLOR_BGR2GRAY);

    std::cout << "Images converted to grayscale."
              << std::endl;

    // 5. Configure StereoSGBM
    int minDisparity = 0;
    int numDisparities = 128;
    int blockSize = 7;

    int channels = 1;

    int P1 = 8 * channels * blockSize * blockSize;
    int P2 = 32 * channels * blockSize * blockSize;

    // Selected algorithm mode
    std::string modeName = "sgbm_3way";

    cv::Ptr<cv::StereoSGBM> stereo =
        cv::StereoSGBM::create(
            minDisparity,
            numDisparities,
            blockSize,
            P1,
            P2,
            1,
            31,
            10,
            100,
            2,
            cv::StereoSGBM::MODE_SGBM_3WAY
        );

    std::cout << "StereoSGBM initialized successfully!"
              << std::endl;

    // 6. Calculate disparity map
    cv::Mat disparity;

    // Warm-up
    stereo->compute(leftGray, rightGray, disparity);

    // Perform 5 measurements
    double totalTime = 0.0;

    for (int i = 0; i < 5; i++)
    {
        auto start = std::chrono::steady_clock::now();

        stereo->compute(leftGray, rightGray, disparity);

        auto end = std::chrono::steady_clock::now();

        double elapsedTime =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        totalTime += elapsedTime;

        std::cout << "Measurement " << i + 1
                  << ": " << elapsedTime << " ms"
                  << std::endl;
    }

    double averageTime = totalTime / 5.0;

    std::cout << "Average computation time: "
              << averageTime << " ms"
              << std::endl;

    std::cout << "Disparity map calculated successfully!"
              << std::endl;

    std::cout << "Disparity map size: "
              << disparity.cols << " x "
              << disparity.rows << std::endl;

    // 7. Create results directory
    std::filesystem::create_directories("results");

    // 8. Save raw disparity data
    std::string rawFileName =
        "results/disparity_raw_mode_" + modeName + ".yml";

    cv::FileStorage file(
        rawFileName,
        cv::FileStorage::WRITE
    );

    if (!file.isOpened())
    {
        std::cerr << "Error: Could not save raw disparity."
                  << std::endl;
        return 1;
    }

    file << "disparity" << disparity;
    file.release();

    // Display disparity range
    double minValue;
    double maxValue;

    cv::minMaxLoc(disparity, &minValue, &maxValue);

    std::cout << "Disparity minimum: "
              << minValue / 16.0 << std::endl;

    std::cout << "Disparity maximum: "
              << maxValue / 16.0 << std::endl;

    // 9. Create normalized disparity visualization
    cv::Mat disparityFloat;
    cv::Mat disparityView;
    cv::Mat validMask;

    disparity.convertTo(
        disparityFloat,
        CV_32F,
        1.0 / 16.0
    );

    // Exclude invalid disparity values
    cv::compare(
        disparity,
        cv::Scalar((minDisparity - 1) * 16),
        validMask,
        cv::CMP_GT
    );

    double minValid;
    double maxValid;

    cv::minMaxLoc(
        disparityFloat,
        &minValid,
        &maxValid,
        nullptr,
        nullptr,
        validMask
    );

    std::cout << "Valid disparity range: "
              << minValid << " - "
              << maxValid << std::endl;

    if (maxValid > minValid)
    {
        disparityFloat.convertTo(
            disparityView,
            CV_8U,
            255.0 / (maxValid - minValid),
            -minValid * 255.0 / (maxValid - minValid)
        );

        disparityView.setTo(0, ~validMask);
    }
    else
    {
        std::cerr << "Error: No valid disparity range."
                  << std::endl;
        return 1;
    }

    // 10. Save disparity visualization
    std::string imageFileName =
        "results/disparity_mode_" + modeName + ".png";

    if (!cv::imwrite(imageFileName, disparityView))
    {
        std::cerr << "Error: Could not save disparity visualization."
                  << std::endl;
        return 1;
    }

    std::cout << "Disparity visualization saved successfully!"
              << std::endl;

    // 11. Calculate valid pixel statistics
    int validPixelCount = cv::countNonZero(validMask);

    int totalPixelCount =
        disparity.rows * disparity.cols;

    double validPercentage =
        100.0 * validPixelCount / totalPixelCount;

    std::cout << "Valid pixels: "
              << validPixelCount << std::endl;

    std::cout << "Total pixels: "
              << totalPixelCount << std::endl;

    std::cout << "Valid pixel percentage: "
              << validPercentage << "%"
              << std::endl;

    return 0;
}
