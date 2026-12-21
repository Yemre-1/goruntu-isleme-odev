#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("dusuk.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Goruntu okunamadi!\n";
        return 1;
    }
    int enKucuk=255, enBuyuk=0;
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            if (p < enKucuk) enKucuk = p;
            if (p > enBuyuk) enBuyuk = p;
        }
    }
    cout << "En kucuk: " << enKucuk << ", en buyuk: " << enBuyuk << "\n";
    if(enKucuk == enBuyuk) {
        cout << "Görüntü tek renk, ölçeklenemez\n";
        return 1;
    }
    Mat sonuc(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
              int p = img.at<uchar>(y, x);
            sonuc.at<uchar>(y, x) = (p - enKucuk) * 255 / (enBuyuk - enKucuk);
        }
    }
    imwrite("cikti.png", sonuc);
    return 0;
}