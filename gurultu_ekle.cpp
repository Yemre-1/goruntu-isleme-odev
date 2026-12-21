#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    RNG rastgele(1);
    Mat gurultulu = img.clone();
    Mat tuzBiber = img.clone();

    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            // Gauss gurultusu: her piksele kucuk rastgele sayi ekle
            int p = img.at<uchar>(y, x) + rastgele.gaussian(25);
            if (p < 0) p = 0;
            if (p > 255) p = 255;
            gurultulu.at<uchar>(y, x) = p;

            // Tuz biber: 100 pikselden yaklasik 5'i siyah, 5'i beyaz
            int zar = rastgele.uniform(0, 100);
            if (zar < 5) tuzBiber.at<uchar>(y, x) = 0;
            else if (zar < 10) tuzBiber.at<uchar>(y, x) = 255;
        }
    }

    imwrite("gurultulu.png", gurultulu);
    imwrite("tuzbiber.png", tuzBiber);
    return 0;
}