#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("dusuk.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    int hist[256] = {0};
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            hist[p]++;
        }
    }

    int cdf[256];
    cdf[0] = hist[0];
    for (int i = 1; i < 256; i++) {
        cdf[i] = cdf[i - 1] + hist[i];
    }

    int cdfMin = 0;
    for (int i = 0; i < 256; i++) {
        if (cdf[i] > 0) {
            cdfMin = cdf[i];
            break;
        }
    }

    int toplam = img.rows * img.cols;
    cout << "Piksel sayisi: " << toplam << " CDF son deger: " << cdf[255] << "\n";
    if (toplam == cdfMin) {
        cout << "Resim tek renk, esitlenemez\n";
        return 1;
    }

    Mat sonuc(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            double oran = (double)(cdf[p] - cdfMin) / (toplam - cdfMin);
            sonuc.at<uchar>(y, x) = round(oran * 255);
        }
    }

    imwrite("cikti_esitleme.png", sonuc);
    return 0;
}
