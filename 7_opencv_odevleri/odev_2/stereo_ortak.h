#pragma once
#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>
using namespace std;
using namespace cv;

const int FARK_SAYISI = 32; // denenecek en büyük kayma (0-31)

// 1. resim solda, 3. resim sağda
bool resimleriOku(Mat& sol, Mat& sag) {
    sol = imread("scene1.row3.col1.ppm", IMREAD_GRAYSCALE);
    sag = imread("scene1.row3.col3.ppm", IMREAD_GRAYSCALE);
    if (sol.empty() || sag.empty()) {
        cout << "Resimler okunamadı\n";
        return false;
    }
    return true;
}

// Veri setindeki doğru harita 3. resme göre ve komşu iki resim için (16 ile çarpılmış).
// Biz 1. ve 3. resmi kullandığımız için kayma 2 katı oluyor. Haritayı 1. resme taşıdım.
Mat dogruHarita() {
    Mat d = imread("truedisp.row3.col3.pgm", IMREAD_GRAYSCALE);
    Mat sonuc(d.size(), CV_32F, Scalar(-1));
    for (int y = 0; y < d.rows; y++) {
        for (int x = 0; x < d.cols; x++) {
            int fark = d.at<uchar>(y, x) / 8;
            if (fark == 0 || x + fark >= d.cols) continue;
            float& hedef = sonuc.at<float>(y, x + fark);
            hedef = max(hedef, (float)fark); // üst üste gelirse yakındaki görünür
        }
    }
    return sonuc;
}

// Yakın yerler kırmızı, uzak yerler mavi, bulunamayan yerler siyah
void haritaKaydet(const Mat& harita, string dosya) {
    Mat gri(harita.size(), CV_8UC1), renkli;
    for (int y = 0; y < harita.rows; y++)
        for (int x = 0; x < harita.cols; x++)
            gri.at<uchar>(y, x) = saturate_cast<uchar>(max(0.0f, harita.at<float>(y, x)) * 255 / (FARK_SAYISI - 1));
    applyColorMap(gri, renkli, COLORMAP_JET);
    for (int y = 0; y < harita.rows; y++)
        for (int x = 0; x < harita.cols; x++)
            if (harita.at<float>(y, x) < 0) renkli.at<Vec3b>(y, x) = Vec3b(0, 0, 0);
    imwrite(dosya, renkli);
}

// Doğru haritadan 2 pikselden fazla sapan sonucu hatalı saydım.
// Soldaki ilk 32 sütunun karşılığı sağ resimde olmayabilir, onları katmadım.
void hataYaz(const Mat& harita, string ad) {
    Mat dogru = dogruHarita();
    int toplam = 0, bulunan = 0, hatali = 0;
    for (int y = 0; y < harita.rows; y++) {
        for (int x = FARK_SAYISI; x < harita.cols; x++) {
            float d = dogru.at<float>(y, x), h = harita.at<float>(y, x);
            if (d < 0) continue;
            toplam++;
            if (h < 0) continue;
            bulunan++;
            if (abs(h - d) > 2) hatali++;
        }
    }
    cout << ad << ": bulunan %" << 100.0 * bulunan / toplam
         << ", bulunanlarda hatalı %" << 100.0 * hatali / bulunan << "\n";
}

double simdiMs() {
    return chrono::duration<double, milli>(chrono::steady_clock::now().time_since_epoch()).count();
}
