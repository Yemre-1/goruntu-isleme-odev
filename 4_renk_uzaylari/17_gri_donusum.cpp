#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

Mat griYap(const Mat& img) {
    Mat gri(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            Vec3b p = img.at<Vec3b>(y, x);
            gri.at<uchar>(y, x) = round(0.114 * p[0] + 0.587 * p[1] + 0.299 * p[2]);
        }
    }
    return gri;
}

int main() {
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    Mat hazir;
    cvtColor(img, hazir, COLOR_BGR2GRAY);
    Mat bizim = griYap(img);

    long long hata = 0;
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            hata += abs(hazir.at<uchar>(y, x) - bizim.at<uchar>(y, x));

    cout << "Piksel sayisi: " << img.rows * img.cols << "\n";
    cout << "Mutlak farklarin toplami: " << hata << "\n";
    imwrite("cikti_gri_hazir.png", hazir);
    imwrite("cikti_gri_bizim.png", bizim);
    return 0;
}
