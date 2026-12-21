#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

void histogramHesapla(const Mat& img, int kanal, int hist[256]) {
    for (int i = 0; i < 256; i++) hist[i] = 0;
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            hist[img.at<Vec3b>(y, x)[kanal]]++;
}

Mat histogramCiz(int hist[256], Scalar renk) {
    int enBuyuk = 1;
    for (int i = 0; i < 256; i++) enBuyuk = max(enBuyuk, hist[i]);
    Mat resim(300, 512, CV_8UC3, Scalar(255, 255, 255));
    for (int i = 0; i < 256; i++) {
        int boy = 280 * log(1 + hist[i]) / log(1 + enBuyuk);
        if (boy > 0) rectangle(resim, Rect(i * 2, 300 - boy, 2, boy), renk, FILLED);
    }
    return resim;
}

int main() {
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    string adlar[3] = {"mavi", "yesil", "kirmizi"};
    Scalar renkler[3] = {Scalar(255, 0, 0), Scalar(0, 160, 0), Scalar(0, 0, 255)};

    for (int k = 0; k < 3; k++) {
        Mat hazir;
        int kanallar[1] = {k};
        int boyut[1] = {256};
        float aralik[2] = {0, 256};
        const float* araliklar[1] = {aralik};
        calcHist(&img, 1, kanallar, Mat(), hazir, 1, boyut, araliklar);

        int hist[256];
        histogramHesapla(img, k, hist);

        int fark = 0;
        for (int i = 0; i < 256; i++) fark += abs(hist[i] - (int)hazir.at<float>(i));
        cout << adlar[k] << " kanali, calcHist ile fark: " << fark << "\n";
        imwrite("cikti_hist_" + adlar[k] + ".png", histogramCiz(hist, renkler[k]));
    }
    return 0;
}
