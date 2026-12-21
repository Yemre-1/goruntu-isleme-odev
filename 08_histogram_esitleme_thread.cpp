#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace cv;

void histogramBul(const Mat& img, int bas, int son, int hist[256]) {
    for (int i = 0; i < 256; i++) hist[i] = 0;
    for (int y = bas; y < son; y++)
        for (int x = 0; x < img.cols; x++)
            hist[img.at<uchar>(y, x)]++;
}

void uygula(const Mat& img, Mat& sonuc, int bas, int son, int tablo[256]) {
    for (int y = bas; y < son; y++)
        for (int x = 0; x < img.cols; x++)
            sonuc.at<uchar>(y, x) = tablo[img.at<uchar>(y, x)];
}

void islem(const Mat& img, Mat& sonuc, int n) {
    int parca[4][256];
    thread t[4];
    for (int i = 0; i < n; i++)
        t[i] = thread(histogramBul, cref(img), i * img.rows / n, (i + 1) * img.rows / n, parca[i]);
    for (int i = 0; i < n; i++) t[i].join();

    int hist[256] = {0};
    for (int i = 0; i < n; i++)
        for (int k = 0; k < 256; k++)
            hist[k] += parca[i][k];

    int cdf[256];
    cdf[0] = hist[0];
    for (int k = 1; k < 256; k++) cdf[k] = cdf[k - 1] + hist[k];

    int cdfMin = 0;
    for (int k = 0; k < 256; k++) {
        if (cdf[k] > 0) {
            cdfMin = cdf[k];
            break;
        }
    }
    int toplam = img.rows * img.cols;
    if (toplam == cdfMin) return;

    int tablo[256];
    for (int k = 0; k < 256; k++) {
        double oran = (double)(cdf[k] - cdfMin) / (toplam - cdfMin);
        tablo[k] = max(0, (int)round(oran * 255));
    }

    for (int i = 0; i < n; i++)
        t[i] = thread(uygula, cref(img), ref(sonuc), i * img.rows / n, (i + 1) * img.rows / n, tablo);
    for (int i = 0; i < n; i++) t[i].join();
}

double sureOlc(const Mat& img, int n, int tekrar) {
    Mat sonuc = img.clone();
    islem(img, sonuc, n);
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < tekrar; i++) islem(img, sonuc, n);
    auto t2 = chrono::steady_clock::now();
    return chrono::duration<double, milli>(t2 - t1).count() / tekrar;
}

void yazdir(const Mat& img, int tekrar) {
    cout << img.cols << "x" << img.rows << "\n";
    cout << "  1 thread: " << sureOlc(img, 1, tekrar) << " ms\n";
    cout << "  4 thread: " << sureOlc(img, 4, tekrar) << " ms\n";
}

int main() {
    Mat img = imread("dusuk.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    Mat tek = img.clone();
    Mat dort = img.clone();
    islem(img, tek, 1);
    islem(img, dort, 4);
    imwrite("cikti_esitleme_thread.png", dort);
    cout << "Sonuclar ayni mi: " << (norm(tek, dort, NORM_L1) == 0 ? "evet" : "hayir") << "\n";

    yazdir(img, 20);
    Mat buyuk;
    resize(img, buyuk, Size(), 10, 10);
    yazdir(buyuk, 5);
    return 0;
}
