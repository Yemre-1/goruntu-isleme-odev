#include "fft_ortak.h"

Matris esikFiltresi(Matris m, double esik) {
    for (auto& satir : m)
        for (Karmasik& k : satir)
            if (abs(k) < esik) k = 0;
    return m;
}

double mae(const Mat& a, const Mat& b) {
    return norm(a, b, NORM_L1) / a.total();
}

double mse(const Mat& a, const Mat& b) {
    double n = norm(a, b, NORM_L2);
    return n * n / a.total();
}

void yazdir(string ad, const Mat& a, const Mat& b) {
    double m = mse(a, b);
    cout << ad << " ZNCC: " << zncc(a, b) << ", MAE: " << mae(a, b) << ", MSE: " << m;
    if (m > 0) cout << ", PSNR: " << 10 * log10(255 * 255 / m);
    cout << "\n";
}

int main() {
    RNG rastgele(1);
    Mat img = resimOku();
    Mat resimler[2] = {gaussGurultu(img, 25, rastgele), tuzBiberGurultu(img, 0.1, rastgele)};
    string adlar[2] = {"Gauss", "Tuz biber"};

    yazdir("Orijinal, DFT ve ters DFT", img, resmeDon(resimDft(img)));

    vector<Mat> satirlar;
    for (int i = 0; i < 2; i++) {
        Matris m = resimDft(resimler[i]);
        yazdir(adlar[i] + " gurultulu", img, resimler[i]);
        yazdir(adlar[i] + " filtresiz ters DFT", img, resmeDon(m));

        double enIyi = -1, enIyiEsik = 0;
        Mat enIyiResim;
        for (double esik = 5000; esik <= 50000; esik += 5000) {
            Mat sonuc = resmeDon(esikFiltresi(m, esik));
            double z = zncc(img, sonuc);
            cout << "  esik " << esik << " ZNCC " << z << "\n";
            if (z > enIyi) {
                enIyi = z;
                enIyiEsik = esik;
                enIyiResim = sonuc;
            }
        }
        yazdir(adlar[i] + " en iyi esik " + to_string((int)enIyiEsik), img, enIyiResim);

        vector<Mat> satir = {img, resimler[i], enIyiResim};
        Mat s;
        hconcat(satir, s);
        satirlar.push_back(s);
    }
    Mat hepsi;
    vconcat(satirlar, hepsi);
    imwrite("cikti_fft_ters.png", hepsi);

    Mat koyu;
    img.convertTo(koyu, CV_8U, 0.75, 20);
    yazdir("0.75*p + 20", img, koyu);
    return 0;
}
