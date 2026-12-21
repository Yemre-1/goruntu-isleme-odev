#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace cv;

void minMaxBul(const Mat& img, int bas, int son, int& enKucuk, int& enBuyuk) {
    int kucuk = 255, buyuk = 0;
    for (int y = bas; y < son; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            if (p < kucuk) kucuk = p;
            if (p > buyuk) buyuk = p;
        }
    }
    enKucuk = kucuk;
    enBuyuk = buyuk;
}

void olcekle(const Mat& img, Mat& sonuc, int bas, int son, int enKucuk, int enBuyuk) {
    for (int y = bas; y < son; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            sonuc.at<uchar>(y, x) = (p - enKucuk) * 255 / (enBuyuk - enKucuk);
        }
    }
}

void islem(const Mat& img, Mat& sonuc, int n) {
    int kucukler[4], buyukler[4];
    thread t[4];
    for (int i = 0; i < n; i++)
        t[i] = thread(minMaxBul, cref(img), i * img.rows / n, (i + 1) * img.rows / n, ref(kucukler[i]), ref(buyukler[i]));
    for (int i = 0; i < n; i++) t[i].join();

    int enKucuk = 255, enBuyuk = 0;
    for (int i = 0; i < n; i++) {
        enKucuk = min(enKucuk, kucukler[i]);
        enBuyuk = max(enBuyuk, buyukler[i]);
    }
    if (enKucuk == enBuyuk) return;

    for (int i = 0; i < n; i++)
        t[i] = thread(olcekle, cref(img), ref(sonuc), i * img.rows / n, (i + 1) * img.rows / n, enKucuk, enBuyuk);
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
    imwrite("cikti_germe_thread.png", dort);
    cout << "Sonuclar ayni mi: " << (norm(tek, dort, NORM_L1) == 0 ? "evet" : "hayir") << "\n";

    yazdir(img, 20);
    Mat buyuk;
    resize(img, buyuk, Size(), 10, 10);
    yazdir(buyuk, 5);
    return 0;
}
