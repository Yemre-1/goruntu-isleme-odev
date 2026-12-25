#include "oznitelikler.h"

// 0 = aynı, büyüdükçe farklı
double oklid(const Vektor& a, const Vektor& b) {
    double toplam = 0;
    for (size_t i = 0; i < a.size(); i++) toplam += (a[i] - b[i]) * (a[i] - b[i]);
    return sqrt(toplam);
}

// 0 = aynı, büyüdükçe farklı. Histogramlar için uygun
double kiKare(const Vektor& a, const Vektor& b) {
    double toplam = 0;
    for (size_t i = 0; i < a.size(); i++)
        if (a[i] + b[i] > 0) toplam += (a[i] - b[i]) * (a[i] - b[i]) / (a[i] + b[i]);
    return toplam / 2;
}

// 1 = aynı yön, 0 = hiç benzemiyor
double kosinus(const Vektor& a, const Vektor& b) {
    double carpim = 0, ka = 0, kb = 0;
    for (size_t i = 0; i < a.size(); i++) {
        carpim += a[i] * b[i];
        ka += a[i] * a[i];
        kb += b[i] * b[i];
    }
    if (ka == 0 || kb == 0) return 0;
    return carpim / sqrt(ka * kb);
}

int main() {
    system("chcp 65001 > nul");
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    string adlar[4] = {"Renk", "LBP", "HOG", "SIFT"};
    Vektor (*cikaranlar[4])(const Mat&) = {renkVektoru, lbpVektoru, hogVektoru, siftVektoru};

    for (int f = 0; f < 4; f++) {
        cout << adlar[f] << "\n";
        Vektor ilk = cikaranlar[f](img(bolgeler[0]).clone());
        for (int i = 0; i < BOLGE_SAYISI; i++) {
            Vektor v = cikaranlar[f](img(bolgeler[i]).clone());
            cout << "  Portakal 1 - " << bolgeAdlari[i] << ": öklid " << oklid(ilk, v)
                 << ", ki-kare " << kiKare(ilk, v) << ", kosinüs " << kosinus(ilk, v) << "\n";
        }
    }
    return 0;
}
