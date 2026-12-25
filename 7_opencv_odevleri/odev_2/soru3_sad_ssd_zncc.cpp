#include "stereo_ortak.h"

// Üç fonksiyonun da parametreleri aynı, hepsinde küçük değer daha benzer demek
typedef double (*BenzerlikFonksiyonu)(const Mat& sol, const Mat& sag, int y, int xSol, int xSag, int yaricap);

double sad(const Mat& sol, const Mat& sag, int y, int xSol, int xSag, int yaricap) {
    double toplam = 0;
    for (int j = -yaricap; j <= yaricap; j++)
        for (int i = -yaricap; i <= yaricap; i++)
            toplam += abs(sol.at<uchar>(y + j, xSol + i) - sag.at<uchar>(y + j, xSag + i));
    return toplam;
}

double ssd(const Mat& sol, const Mat& sag, int y, int xSol, int xSag, int yaricap) {
    double toplam = 0;
    for (int j = -yaricap; j <= yaricap; j++) {
        for (int i = -yaricap; i <= yaricap; i++) {
            double fark = sol.at<uchar>(y + j, xSol + i) - sag.at<uchar>(y + j, xSag + i);
            toplam += fark * fark;
        }
    }
    return toplam;
}

double zncc(const Mat& sol, const Mat& sag, int y, int xSol, int xSag, int yaricap) {
    int n = (2 * yaricap + 1) * (2 * yaricap + 1);
    double ortSol = 0, ortSag = 0;
    for (int j = -yaricap; j <= yaricap; j++) {
        for (int i = -yaricap; i <= yaricap; i++) {
            ortSol += sol.at<uchar>(y + j, xSol + i);
            ortSag += sag.at<uchar>(y + j, xSag + i);
        }
    }
    ortSol /= n;
    ortSag /= n;

    double pay = 0, kareSol = 0, kareSag = 0;
    for (int j = -yaricap; j <= yaricap; j++) {
        for (int i = -yaricap; i <= yaricap; i++) {
            double a = sol.at<uchar>(y + j, xSol + i) - ortSol;
            double b = sag.at<uchar>(y + j, xSag + i) - ortSag;
            pay += a * b;
            kareSol += a * a;
            kareSag += b * b;
        }
    }
    if (kareSol == 0 || kareSag == 0) return 0; // düz blok, benzerlik hesaplanamıyor
    return -pay / sqrt(kareSol * kareSag); // ZNCC'de büyük değer iyi, o yüzden eksi koydum
}

Mat blokEslestir(const Mat& sol, const Mat& sag, int yaricap, BenzerlikFonksiyonu benzerlik) {
    Mat harita(sol.size(), CV_32F, Scalar(-1));
    for (int y = yaricap; y < sol.rows - yaricap; y++) {
        for (int x = yaricap; x < sol.cols - yaricap; x++) {
            double enAz = DBL_MAX;
            for (int d = 0; d < FARK_SAYISI && x - d >= yaricap; d++) {
                double m = benzerlik(sol, sag, y, x, x - d, yaricap);
                if (m < enAz) {
                    enAz = m;
                    harita.at<float>(y, x) = d;
                }
            }
        }
    }
    return harita;
}

int main() {
    system("chcp 65001 > nul");
    Mat sol, sag;
    if (!resimleriOku(sol, sag)) return 1;

    // İki kameranın ışığı farklı olsaydı ne olurdu diye sağ resmi biraz parlattım
    Mat sagParlak;
    sag.convertTo(sagParlak, -1, 1.1, 15);

    string adlar[3] = {"SAD", "SSD", "ZNCC"};
    BenzerlikFonksiyonu fonksiyonlar[3] = {sad, ssd, zncc};
    for (int i = 0; i < 3; i++) {
        double t = simdiMs();
        Mat harita = blokEslestir(sol, sag, 4, fonksiyonlar[i]);
        cout << adlar[i] << " süre: " << simdiMs() - t << " ms\n";
        hataYaz(harita, "  normal");
        haritaKaydet(harita, "cikti_" + adlar[i] + ".png");

        harita = blokEslestir(sol, sagParlak, 4, fonksiyonlar[i]);
        hataYaz(harita, "  sağ resim parlak");
        haritaKaydet(harita, "cikti_" + adlar[i] + "_parlak.png");
    }
    return 0;
}
