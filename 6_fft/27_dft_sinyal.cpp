#include "fft_ortak.h"

vector<Karmasik> harmonikBul(const vector<double>& v) {
    vector<Karmasik> k(v.begin(), v.end());
    return dft1(k, false);
}

vector<double> genlikBul(const vector<Karmasik>& h) {
    vector<double> g(h.size());
    for (int i = 0; i < (int)h.size(); i++) g[i] = 2 * abs(h[i]) / h.size();
    return g;
}

vector<double> frekansFiltresi(const vector<double>& v, double esik) {
    vector<Karmasik> h = harmonikBul(v);
    vector<double> g = genlikBul(h);
    for (int i = 0; i < (int)h.size(); i++)
        if (g[i] < esik) h[i] = 0;
    h = dft1(h, true);
    vector<double> sonuc(v.size());
    for (int i = 0; i < (int)v.size(); i++) sonuc[i] = h[i].real();
    return sonuc;
}

double hata(const vector<double>& a, const vector<double>& b) {
    double toplam = 0;
    for (int i = 0; i < (int)a.size(); i++) toplam += (a[i] - b[i]) * (a[i] - b[i]);
    return sqrt(toplam / a.size());
}

vector<double> topla(const vector<double>& a, const vector<double>& b) {
    vector<double> sonuc(a.size());
    for (int i = 0; i < (int)a.size(); i++) sonuc[i] = a[i] + b[i];
    return sonuc;
}

int main() {
    RNG rastgele(1);
    const int N = 1024;
    vector<double> temiz1(N), temiz2(N);
    sinusDoldur(temiz1, 12, 50, 0);
    sinusDoldur(temiz2, 5, 30, 0);
    vector<double> s1 = gurultuEkle(temiz1, 0.5, rastgele);
    vector<double> s2 = gurultuEkle(temiz2, 0.5, rastgele);

    vector<Karmasik> bizim = harmonikBul(s1);
    Mat giris(1, N, CV_64F, s1.data()), hazir;
    dft(giris, hazir, DFT_COMPLEX_OUTPUT);
    double fark = 0;
    for (int i = 0; i < N; i++) {
        Vec2d h = hazir.at<Vec2d>(0, i);
        fark = max(fark, abs(bizim[i] - Karmasik(h[0], h[1])));
    }
    cout << "OpenCV dft ile en buyuk fark: " << fark << "\n";

    string adlar[3] = {"50 Hz genlik 12", "30 Hz genlik 5", "Toplam"};
    string dosyalar[3] = {"50hz", "30hz", "toplam"};
    vector<double> temizler[3] = {temiz1, temiz2, topla(temiz1, temiz2)};
    vector<double> gurultululer[3] = {s1, s2, topla(s1, s2)};

    for (int i = 0; i < 3; i++) {
        vector<double> g = genlikBul(harmonikBul(gurultululer[i]));
        double enBuyukGurultu = 0;
        for (int k = 1; k < N / 2; k++)
            if (k != 30 && k != 50) enBuyukGurultu = max(enBuyukGurultu, g[k]);

        vector<double> filtreli = frekansFiltresi(gurultululer[i], 2);
        cout << adlar[i] << "\n";
        cout << "  30. harmonik: " << g[30] << ", 50. harmonik: " << g[50] << ", digerlerinin en buyugu: " << enBuyukGurultu << "\n";
        cout << "  hata once: " << hata(temizler[i], gurultululer[i]) << ", filtreden sonra: " << hata(temizler[i], filtreli) << "\n";

        vector<Mat> grafikler = {
            sinyalCiz(temizler[i], adlar[i] + " temiz"),
            sinyalCiz(gurultululer[i], "Gurultulu"),
            harmonikCiz(genlikBul(harmonikBul(temizler[i])), 100, "Temiz sinyalin harmonikleri"),
            harmonikCiz(g, 100, "Gurultulu sinyalin harmonikleri"),
            sinyalCiz(filtreli, "Frekans filtresinden sonra")
        };
        Mat hepsi;
        vconcat(grafikler, hepsi);
        imwrite("cikti_fft_" + dosyalar[i] + ".png", hepsi);
    }
    return 0;
}
