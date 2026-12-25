#include "stereo_ortak.h"

// Soldaki her blok için sağ resimde aynı satırda en benzer bloğu arar
Mat blokEslestir(const Mat& sol, const Mat& sag, int yaricap) {
    Mat harita(sol.size(), CV_32F, Scalar(-1));
    for (int y = yaricap; y < sol.rows - yaricap; y++) {
        for (int x = yaricap; x < sol.cols - yaricap; x++) {
            int enAz = INT_MAX, enIyi = -1;
            for (int d = 0; d < FARK_SAYISI && x - d >= yaricap; d++) {
                int toplam = 0; // piksel farklarının toplamı
                for (int j = -yaricap; j <= yaricap; j++)
                    for (int i = -yaricap; i <= yaricap; i++)
                        toplam += abs(sol.at<uchar>(y + j, x + i) - sag.at<uchar>(y + j, x - d + i));
                if (toplam < enAz) {
                    enAz = toplam;
                    enIyi = d;
                }
            }
            harita.at<float>(y, x) = enIyi;
        }
    }
    return harita;
}

int main() {
    system("chcp 65001 > nul");
    Mat sol, sag;
    if (!resimleriOku(sol, sag)) return 1;

    int bloklar[3] = {5, 9, 15};
    for (int blok : bloklar) {
        double t = simdiMs();
        Mat harita = blokEslestir(sol, sag, blok / 2);
        cout << "Blok " << blok << "x" << blok << " süre: " << simdiMs() - t << " ms\n";
        hataYaz(harita, "  Kendi kodum");
        haritaKaydet(harita, "cikti_kendi_blok" + to_string(blok) + ".png");
    }
    return 0;
}
