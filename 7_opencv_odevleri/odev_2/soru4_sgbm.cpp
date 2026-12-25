#include "stereo_ortak.h"

const int D = FARK_SAYISI;

// Her piksel ve her kayma için 3x3 blokta SAD
vector<int> maliyetHesapla(const Mat& sol, const Mat& sag) {
    int W = sol.cols, H = sol.rows;
    vector<int> maliyet(W * H * D, 255 * 9);
    for (int y = 1; y < H - 1; y++)
        for (int x = 1; x < W - 1; x++)
            for (int d = 0; d < D && x - d >= 1; d++) {
                int toplam = 0;
                for (int j = -1; j <= 1; j++)
                    for (int i = -1; i <= 1; i++)
                        toplam += abs(sol.at<uchar>(y + j, x + i) - sag.at<uchar>(y + j, x - d + i));
                maliyet[(y * W + x) * D + d] = toplam;
            }
    return maliyet;
}

// Bir yönde ilerleyip maliyetleri biriktirir. dx, dy: gidilen yön
void yonEkle(const vector<int>& maliyet, vector<int>& toplam, int W, int H, int dx, int dy, int P1, int P2) {
    vector<int> L(W * H * D);
    // önceki piksel önce hesaplanmış olsun diye gerekirse tersten geziyorum
    bool ileri = dy > 0 || (dy == 0 && dx > 0);
    for (int k = 0; k < W * H; k++) {
        int n = ileri ? k : W * H - 1 - k;
        int y = n / W, x = n % W;
        int ox = x - dx, oy = y - dy; // bu yöndeki önceki piksel
        int* simdi = &L[n * D];
        const int* m = &maliyet[n * D];

        if (ox < 0 || ox >= W || oy < 0 || oy >= H) {
            for (int d = 0; d < D; d++) simdi[d] = m[d];
        } else {
            int* once = &L[(oy * W + ox) * D];
            int enAz = *min_element(once, once + D);
            for (int d = 0; d < D; d++) {
                int secim = min(once[d], enAz + P2);                 // aynı kayma veya büyük değişim
                if (d > 0) secim = min(secim, once[d - 1] + P1);     // 1 birim değişim
                if (d < D - 1) secim = min(secim, once[d + 1] + P1);
                simdi[d] = m[d] + secim - enAz;
            }
        }
        for (int d = 0; d < D; d++) toplam[n * D + d] += simdi[d];
    }
}

Mat sgbm(const Mat& sol, const Mat& sag, int P1, int P2) {
    int W = sol.cols, H = sol.rows;
    vector<int> maliyet = maliyetHesapla(sol, sag);
    vector<int> toplam(W * H * D, 0);

    int yonler[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}};
    for (auto& yon : yonler)
        yonEkle(maliyet, toplam, W, H, yon[0], yon[1], P1, P2);

    // toplamı en küçük olan kayma seçiliyor
    Mat harita(sol.size(), CV_32F);
    for (int n = 0; n < W * H; n++) {
        int* t = &toplam[n * D];
        harita.at<float>(n / W, n % W) = min_element(t, t + D) - t;
    }
    return harita;
}

int main() {
    system("chcp 65001 > nul");
    Mat sol, sag;
    if (!resimleriOku(sol, sag)) return 1;

    int degerler[4][2] = {{0, 0}, {20, 80}, {72, 288}, {1000, 4000}};
    for (auto& p : degerler) {
        double t = simdiMs();
        Mat harita = sgbm(sol, sag, p[0], p[1]);
        cout << "P1=" << p[0] << " P2=" << p[1] << " süre: " << simdiMs() - t << " ms\n";
        hataYaz(harita, "  Kendi SGBM");
        haritaKaydet(harita, "cikti_kendi_sgbm_P2_" + to_string(p[1]) + ".png");
    }
    return 0;
}
