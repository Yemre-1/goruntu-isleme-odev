#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

void gurultuEkle(Mat& img, RNG& rastgele) {
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            img.at<uchar>(y, x) = saturate_cast<uchar>(img.at<uchar>(y, x) + rastgele.gaussian(6));
}

int main() {
    RNG rastgele(1);

    Mat a(400, 400, CV_8UC1, Scalar(210));
    circle(a, Point(100, 100), 60, Scalar(90), FILLED);
    circle(a, Point(280, 90), 40, Scalar(130), FILLED);
    circle(a, Point(270, 270), 85, Scalar(60), FILLED);
    circle(a, Point(90, 290), 30, Scalar(110), FILLED);
    rectangle(a, Rect(30, 345, 120, 35), Scalar(140), FILLED);
    gurultuEkle(a, rastgele);
    imwrite("cemberler.png", a);

    Mat b(400, 400, CV_8UC1, Scalar(210));
    circle(b, Point(130, 140), 90, Scalar(90), FILLED);
    circle(b, Point(130, 140), 60, Scalar(170), FILLED);
    circle(b, Point(130, 140), 30, Scalar(60), FILLED);
    circle(b, Point(290, 290), 70, Scalar(120), FILLED);
    circle(b, Point(290, 290), 40, Scalar(200), FILLED);
    circle(b, Point(320, 90), 45, Scalar(80), FILLED);
    rectangle(b, Rect(40, 290, 110, 70), Scalar(110), FILLED);
    gurultuEkle(b, rastgele);
    imwrite("esmerkezli.png", b);
    return 0;
}
