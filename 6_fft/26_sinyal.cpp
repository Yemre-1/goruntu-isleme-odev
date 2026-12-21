#include "fft_ortak.h"

vector<double> gaussFiltre(const vector<double>& v) {
    double f[5] = {1 / 16.0, 4 / 16.0, 6 / 16.0, 4 / 16.0, 1 / 16.0};
    int n = v.size();
    vector<double> sonuc(n);
    for (int i = 0; i < n; i++)
        for (int k = -2; k <= 2; k++)
            sonuc[i] += v[max(0, min(n - 1, i + k))] * f[k + 2];
    return sonuc;
}

vector<double> medyanFiltre(const vector<double>& v) {
    int n = v.size();
    vector<double> sonuc(n);
    for (int i = 0; i < n; i++) {
        double komsu[5];
        for (int k = -2; k <= 2; k++) komsu[k + 2] = v[max(0, min(n - 1, i + k))];
        sort(komsu, komsu + 5);
        sonuc[i] = komsu[2];
    }
    return sonuc;
}

double hata(const vector<double>& a, const vector<double>& b) {
    double toplam = 0;
    for (int i = 0; i < (int)a.size(); i++) toplam += (a[i] - b[i]) * (a[i] - b[i]);
    return sqrt(toplam / a.size());
}

int main() {
    RNG rastgele(1);
    vector<double> temiz(256);
    sinusDoldur(temiz, 10, 4, 0.5);
    vector<double> gurultulu = gurultuEkle(temiz, 0.4, rastgele);
    vector<double> gauss = gaussFiltre(gurultulu);
    vector<double> medyan = medyanFiltre(gurultulu);
    vector<double> ikisi = medyanFiltre(gauss);

    vector<Mat> grafikler = {
        sinyalCiz(temiz, "Temiz sinus"),
        sinyalCiz(gurultulu, "Gurultulu"),
        sinyalCiz(gauss, "Gauss"),
        sinyalCiz(medyan, "Medyan"),
        sinyalCiz(ikisi, "Gauss sonra medyan")
    };
    Mat hepsi;
    vconcat(grafikler, hepsi);
    imwrite("cikti_sinyal_filtre.png", hepsi);

    cout << "Temiz sinyale gore hata (RMSE)\n";
    cout << "Gurultulu: " << hata(temiz, gurultulu) << "\n";
    cout << "Gauss: " << hata(temiz, gauss) << "\n";
    cout << "Medyan: " << hata(temiz, medyan) << "\n";
    cout << "Gauss sonra medyan: " << hata(temiz, ikisi) << "\n";
    return 0;
}
