#include "fft_ortak.h"

double yuksekEnerji(const Matris& m) {
    double toplam = 0, yuksek = 0;
    int n = m.size();
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            if (y == 0 && x == 0) continue;
            double e = norm(m[y][x]);
            toplam += e;
            if (merkezeUzaklik(y, x, n, n) > 64) yuksek += e;
        }
    }
    return 100 * yuksek / toplam;
}

int main() {
    RNG rastgele(1);
    Mat img = resimOku();
    Mat resimler[3] = {img, gaussGurultu(img, 25, rastgele), tuzBiberGurultu(img, 0.1, rastgele)};
    string adlar[3] = {"Orijinal", "Gauss", "Tuz biber"};

    Mat giris, hazir;
    img.convertTo(giris, CV_64F);
    dft(giris, hazir, DFT_COMPLEX_OUTPUT);
    Matris bizim = resimDft(img);
    double fark = 0;
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            Vec2d h = hazir.at<Vec2d>(y, x);
            fark = max(fark, abs(bizim[y][x] - Karmasik(h[0], h[1])));
        }
    }
    cout << "OpenCV dft ile en buyuk fark: " << fark << "\n";

    vector<Mat> ust, alt;
    for (int i = 0; i < 3; i++) {
        Matris m = resimDft(resimler[i]);
        cout << adlar[i] << " yuksek frekans enerjisi: %" << yuksekEnerji(m) << "\n";
        ust.push_back(resimler[i]);
        alt.push_back(harmonikResmi(m));
    }
    Mat a, b, hepsi;
    hconcat(ust, a);
    hconcat(alt, b);
    vconcat(a, b, hepsi);
    imwrite("cikti_fft_harmonik.png", hepsi);
    return 0;
}
