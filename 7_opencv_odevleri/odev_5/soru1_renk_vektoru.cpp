#include "oznitelikler.h"

int main() {
    system("chcp 65001 > nul");
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    Mat isaretli = img.clone();
    for (int i = 0; i < BOLGE_SAYISI; i++) {
        rectangle(isaretli, bolgeler[i], Scalar(255, 255, 255), 2);
        putText(isaretli, to_string(i + 1), bolgeler[i].tl() + Point(5, 25), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 255), 2);
    }
    imwrite("cikti_bolgeler.png", isaretli);

    // vektörleri çubuk grafik olarak çizdim: mavi, yeşil ve kırmızı kanal yan yana
    Mat grafik(BOLGE_SAYISI * 110, 48 * 10, CV_8UC3, Scalar(255, 255, 255));
    Scalar renkler[3] = {Scalar(255, 0, 0), Scalar(0, 160, 0), Scalar(0, 0, 255)};
    for (int i = 0; i < BOLGE_SAYISI; i++) {
        Vektor v = renkVektoru(img(bolgeler[i]));
        cout << i + 1 << " - " << bolgeAdlari[i] << " (" << v.size() << " sayı): ";
        for (float a : v) cout << cvRound(a * 1000) / 1000.0 << " ";
        cout << "\n\n";
        for (int k = 0; k < 48; k++) {
            int boy = v[k] * 300; // bir kanalın toplamı 1/3, en fazla 100 piksel
            if (boy > 0) rectangle(grafik, Rect(k * 10, (i + 1) * 110 - boy, 9, boy), renkler[k / 16], FILLED);
        }
        line(grafik, Point(0, (i + 1) * 110 - 1), Point(480, (i + 1) * 110 - 1), Scalar(0, 0, 0));
    }
    imwrite("cikti_renk_vektorleri.png", grafik);
    return 0;
}
