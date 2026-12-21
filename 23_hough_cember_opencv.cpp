#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("cemberler.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat yumusak, kenar, temiz;
    GaussianBlur(img, yumusak, Size(5, 5), 0);
    Canny(yumusak, kenar, 80, 160);
    dilate(kenar, kenar, Mat::ones(3, 3, CV_8U));
    medianBlur(kenar, temiz, 3);
    imwrite("cikti_hough_cember_kenar.png", temiz);

    vector<Vec3f> cemberler;
    HoughCircles(temiz, cemberler, HOUGH_GRADIENT, 1, 40, 100, 30, 15, 100);

    Mat sonuc;
    cvtColor(img, sonuc, COLOR_GRAY2BGR);
    for (Vec3f c : cemberler) {
        cout << "merkez (" << c[0] << ", " << c[1] << ") yaricap " << c[2] << "\n";
        circle(sonuc, Point(cvRound(c[0]), cvRound(c[1])), cvRound(c[2]), Scalar(0, 0, 255), 2);
        circle(sonuc, Point(cvRound(c[0]), cvRound(c[1])), 2, Scalar(0, 255, 0), FILLED);
    }
    imwrite("cikti_hough_cember_opencv.png", sonuc);
    return 0;
}
