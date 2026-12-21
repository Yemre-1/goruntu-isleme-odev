#include "fft_ortak.h"

double alcak(double d, double sinir) {
    return exp(-d * d / (2 * sinir * sinir));
}

double filtreDegeri(int tur, double d) {
    if (tur == 0) return alcak(d, 30);
    if (tur == 1) return 1 - alcak(d, 30);
    if (tur == 2) return alcak(d, 60) - alcak(d, 15);
    return 1 - (alcak(d, 60) - alcak(d, 15));
}

Matris filtrele(Matris m, int tur) {
    int satir = m.size(), sutun = m[0].size();
    for (int y = 0; y < satir; y++)
        for (int x = 0; x < sutun; x++)
            m[y][x] *= filtreDegeri(tur, merkezeUzaklik(y, x, satir, sutun));
    return m;
}

double kenarGucu(const Mat& img) {
    Mat gx, gy, g;
    Sobel(img, gx, CV_32F, 1, 0);
    Sobel(img, gy, CV_32F, 0, 1);
    magnitude(gx, gy, g);
    return mean(g)[0];
}

int main() {
    RNG rastgele(1);
    Mat img = resimOku();
    Mat resimler[3] = {img, gaussGurultu(img, 25, rastgele), tuzBiberGurultu(img, 0.1, rastgele)};
    string adlar[3] = {"Orijinal", "Gauss", "Tuz biber"};
    string filtreler[4] = {"low-pass", "high-pass", "band-pass", "band-reject"};

    vector<Mat> satirlar;
    for (int i = 0; i < 3; i++) {
        Matris m = resimDft(resimler[i]);
        cout << adlar[i] << "  parlaklik: " << mean(resimler[i])[0] << ", kenar: " << kenarGucu(resimler[i]) << ", ZNCC: " << zncc(img, resimler[i]) << "\n";
        vector<Mat> satir = {resimler[i]};
        for (int tur = 0; tur < 4; tur++) {
            Matris f = filtrele(m, tur);
            double parlaklik = f[0][0].real() / (img.rows * img.cols);
            Mat sonuc = resmeDon(f, tur == 1 || tur == 2 ? 128 : 0);
            cout << "  " << filtreler[tur] << " parlaklik: " << parlaklik << ", kenar: " << kenarGucu(sonuc) << ", ZNCC: " << zncc(img, sonuc) << "\n";
            satir.push_back(sonuc);
        }
        Mat s;
        hconcat(satir, s);
        satirlar.push_back(s);
    }
    Mat hepsi;
    vconcat(satirlar, hepsi);
    imwrite("cikti_fft_filtreler.png", hepsi);
    return 0;
}
