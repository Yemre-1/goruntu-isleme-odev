#include "oznitelikler.h"
#include <fstream>

void dosyayaYaz(ofstream& dosya, string bolge, string ad, const Vektor& v) {
    dosya << bolge << ";" << ad;
    for (float a : v) dosya << ";" << a;
    dosya << "\n";
    cout << "  " << ad << ": " << v.size() << " sayı, ilk 5: ";
    for (int i = 0; i < 5; i++) cout << v[i] << " ";
    cout << "\n";
}

int main() {
    system("chcp 65001 > nul");
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    ofstream dosya("cikti_vektorler.csv");
    for (int i = 0; i < BOLGE_SAYISI; i++) {
        Mat roi = img(bolgeler[i]).clone();
        cout << bolgeAdlari[i] << "\n";
        dosyayaYaz(dosya, bolgeAdlari[i], "Renk", renkVektoru(roi));
        dosyayaYaz(dosya, bolgeAdlari[i], "LBP", lbpVektoru(roi));
        dosyayaYaz(dosya, bolgeAdlari[i], "HOG", hogVektoru(roi));
        dosyayaYaz(dosya, bolgeAdlari[i], "SIFT", siftVektoru(roi));
    }
    return 0;
}
