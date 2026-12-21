#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace cv;

const int N = 8;
int tablo[N][N][256];

void tabloHesapla(const Mat& img, int i, int j, double limit) {
    int y1 = i * img.rows / N, y2 = (i + 1) * img.rows / N;
    int x1 = j * img.cols / N, x2 = (j + 1) * img.cols / N;
    int alan = (y2 - y1) * (x2 - x1);

    int hist[256] = {0};
    for (int y = y1; y < y2; y++)
        for (int x = x1; x < x2; x++)
            hist[img.at<uchar>(y, x)]++;

    int sinir = max(1, (int)(limit * alan / 256));
    int fazla = 0;
    for (int k = 0; k < 256; k++) {
        if (hist[k] > sinir) {
            fazla += hist[k] - sinir;
            hist[k] = sinir;
        }
    }
    double ek = fazla / 256.0;

    double cdf = 0;
    for (int k = 0; k < 256; k++) {
        cdf += hist[k] + ek;
        tablo[i][j][k] = min(255, (int)round(cdf * 255 / alan));
    }
}

void tablolar(const Mat& img, int bas, int son) {
    for (int i = bas; i < son; i++)
        for (int j = 0; j < N; j++)
            tabloHesapla(img, i, j, 2.0);
}

void karistir(const Mat& img, Mat& sonuc, int bas, int son) {
    double parcaY = (double)img.rows / N;
    double parcaX = (double)img.cols / N;
    for (int y = bas; y < son; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            double fy = y / parcaY - 0.5;
            double fx = x / parcaX - 0.5;
            int i1 = floor(fy), j1 = floor(fx);
            double b = fy - i1;
            double a = fx - j1;
            int i2 = min(i1 + 1, N - 1), j2 = min(j1 + 1, N - 1);
            i1 = max(i1, 0);
            j1 = max(j1, 0);
            double ust = (1 - a) * tablo[i1][j1][p] + a * tablo[i1][j2][p];
            double alt = (1 - a) * tablo[i2][j1][p] + a * tablo[i2][j2][p];
            sonuc.at<uchar>(y, x) = round((1 - b) * ust + b * alt);
        }
    }
}

void islem(const Mat& img, Mat& sonuc, int n) {
    thread t[4];
    for (int i = 0; i < n; i++)
        t[i] = thread(tablolar, cref(img), i * N / n, (i + 1) * N / n);
    for (int i = 0; i < n; i++) t[i].join();

    for (int i = 0; i < n; i++)
        t[i] = thread(karistir, cref(img), ref(sonuc), i * img.rows / n, (i + 1) * img.rows / n);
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
    imwrite("cikti_clahe_thread.png", dort);
    cout << "Sonuclar ayni mi: " << (norm(tek, dort, NORM_L1) == 0 ? "evet" : "hayir") << "\n";

    yazdir(img, 20);
    Mat buyuk;
    resize(img, buyuk, Size(), 10, 10);
    yazdir(buyuk, 5);
    return 0;
}
