#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

const int N = 8;       // resmi 8x8 parcaya boluyoruz
int tablo[N][N][256];  // her parcanin donusum tablosu

// Bir parcanin tablosunu hesaplar
void tabloHesapla(const Mat& img, int i, int j, double limit) {
    int y1 = i * img.rows / N, y2 = (i + 1) * img.rows / N;
    int x1 = j * img.cols / N, x2 = (j + 1) * img.cols / N;
    int alan = (y2 - y1) * (x2 - x1);

    // histogram
    int hist[256] = {0};
    for (int y = y1; y < y2; y++)
        for (int x = x1; x < x2; x++)
            hist[img.at<uchar>(y, x)]++;

    // limiti asan kismi kes
    int sinir = max(1, (int)(limit * alan / 256));
    int fazla = 0;
    for (int k = 0; k < 256; k++) {
        if (hist[k] > sinir) {
            fazla += hist[k] - sinir;
            hist[k] = sinir;
        }
    }

    // kesilenleri herkese esit dagit
    double ek = fazla / 256.0;

    // CDF ile tabloyu doldur
    double cdf = 0;
    for (int k = 0; k < 256; k++) {
        cdf += hist[k] + ek;
        tablo[i][j][k] = min(255, (int)round(cdf * 255 / alan));
    }
}

int main() {
    Mat img = imread("dusuk.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    // 1) OpenCV'nin hazir CLAHE fonksiyonu
    Mat hazir;
    Ptr<CLAHE> clahe = createCLAHE(2.0, Size(N, N));
    clahe->apply(img, hazir);
    imwrite("cikti_clahe_hazir.png", hazir);

    // 2) kendi CLAHE'miz: once her parcanin tablosu
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            tabloHesapla(img, i, j, 2.0);

    // sonra her piksel icin en yakin 4 parcanin karisimi
    double parcaY = (double)img.rows / N;
    double parcaX = (double)img.cols / N;
    Mat sonuc(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);

            double fy = y / parcaY - 0.5;
            double fx = x / parcaX - 0.5;
            int i1 = floor(fy), j1 = floor(fx);
            double b = fy - i1;  // alt parcanin agirligi
            double a = fx - j1;  // sag parcanin agirligi

            // resmin disina tasma
            int i2 = min(i1 + 1, N - 1), j2 = min(j1 + 1, N - 1);
            i1 = max(i1, 0);
            j1 = max(j1, 0);

            double ust = (1 - a) * tablo[i1][j1][p] + a * tablo[i1][j2][p];
            double alt = (1 - a) * tablo[i2][j1][p] + a * tablo[i2][j2][p];
            sonuc.at<uchar>(y, x) = round((1 - b) * ust + b * alt);
        }
    }
    imwrite("cikti_clahe_kendi.png", sonuc);

    // 3) ikisini karsilastir
    double toplamFark = 0;
    int enBuyukFark = 0;
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int fark = abs(hazir.at<uchar>(y, x) - sonuc.at<uchar>(y, x));
            toplamFark += fark;
            enBuyukFark = max(enBuyukFark, fark);
        }
    }
    cout << "Ortalama fark: " << toplamFark / (img.rows * img.cols) << "\n";
    cout << "En buyuk fark: " << enBuyukFark << "\n";
    return 0;
}