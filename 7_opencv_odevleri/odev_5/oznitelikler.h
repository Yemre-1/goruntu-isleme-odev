#pragma once
#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

typedef vector<float> Vektor;

const int BOLGE_SAYISI = 4;
const string bolgeAdlari[BOLGE_SAYISI] = {"Portakal 1", "Portakal 2", "Limon", "Yeşil limon"};
const Rect bolgeler[BOLGE_SAYISI] = {Rect(120, 230, 80, 80), Rect(170, 330, 80, 80), Rect(360, 320, 80, 80), Rect(380, 150, 80, 80)};

// Toplamı 1 yapar, böylece bölge büyüklüğü sonucu etkilemez
void toplamiBirYap(Vektor& v) {
    float toplam = 0;
    for (float a : v) toplam += a;
    if (toplam > 0)
        for (float& a : v) a /= toplam;
}

// Her kanal için 16 sele: 16 + 16 + 16 = 48 sayı
Vektor renkVektoru(const Mat& roi) {
    Vektor v(48, 0);
    for (int y = 0; y < roi.rows; y++)
        for (int x = 0; x < roi.cols; x++)
            for (int k = 0; k < 3; k++)
                v[k * 16 + roi.at<Vec3b>(y, x)[k] / 16]++;
    toplamiBirYap(v);
    return v;
}

// LBP kodlarının histogramı: 256 sayı
Vektor lbpVektoru(const Mat& roi) {
    Mat gri;
    cvtColor(roi, gri, COLOR_BGR2GRAY);
    int dy[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int dx[8] = {-1, 0, 1, 1, 1, 0, -1, -1};
    Vektor v(256, 0);
    for (int y = 1; y < gri.rows - 1; y++) {
        for (int x = 1; x < gri.cols - 1; x++) {
            int kod = 0;
            for (int k = 0; k < 8; k++)
                if (gri.at<uchar>(y + dy[k], x + dx[k]) >= gri.at<uchar>(y, x))
                    kod += 1 << (7 - k);
            v[kod]++;
        }
    }
    toplamiBirYap(v);
    return v;
}

// Bölge 64x64 yapılıyor, 8x8 hücre, 9 yön, 2x2 blok: 7 x 7 x 36 = 1764 sayı
Vektor hogVektoru(const Mat& roi) {
    Mat gri;
    cvtColor(roi, gri, COLOR_BGR2GRAY);
    resize(gri, gri, Size(64, 64));
    float hist[8][8][9] = {};
    for (int y = 1; y < 63; y++) {
        for (int x = 1; x < 63; x++) {
            float gx = gri.at<uchar>(y, x + 1) - gri.at<uchar>(y, x - 1);
            float gy = gri.at<uchar>(y + 1, x) - gri.at<uchar>(y - 1, x);
            float aci = atan2(gy, gx) * 180 / CV_PI;
            if (aci < 0) aci += 180;
            hist[y / 8][x / 8][(int)(aci / 20) % 9] += sqrt(gx * gx + gy * gy);
        }
    }
    Vektor v;
    for (int by = 0; by < 7; by++) {
        for (int bx = 0; bx < 7; bx++) {
            Vektor blok;
            for (int j = 0; j < 2; j++)
                for (int i = 0; i < 2; i++)
                    for (int k = 0; k < 9; k++) blok.push_back(hist[by + j][bx + i][k]);
            float kare = 0;
            for (float a : blok) kare += a * a;
            for (float a : blok) v.push_back(a / sqrt(kare + 1));
        }
    }
    return v;
}

// Bölgedeki SIFT vektörlerinin ortalaması: 128 sayı.
// Nokta sayısı her bölgede farklı, ortalama alınca uzunluk hep aynı oluyor
Vektor siftVektoru(const Mat& roi) {
    Mat gri, tanimlayici;
    cvtColor(roi, gri, COLOR_BGR2GRAY);
    vector<KeyPoint> noktalar;
    SIFT::create()->detectAndCompute(gri, noArray(), noktalar, tanimlayici);
    Vektor v(128, 0);
    for (int i = 0; i < tanimlayici.rows; i++)
        for (int k = 0; k < 128; k++)
            v[k] += tanimlayici.at<float>(i, k);
    toplamiBirYap(v);
    return v;
}
