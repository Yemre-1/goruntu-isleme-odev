#include "stereo_ortak.h"

int main() {
    system("chcp 65001 > nul");
    Mat sol, sag;
    if (!resimleriOku(sol, sag)) return 1;

    haritaKaydet(dogruHarita(), "cikti_dogru_harita.png");

    Mat ham, bm, sgbm;
    double t = simdiMs();
    StereoBM::create(FARK_SAYISI, 15)->compute(sol, sag, ham);
    cout << "StereoBM süre: " << simdiMs() - t << " ms\n";
    ham.convertTo(bm, CV_32F, 1.0 / 16); // OpenCV sonucu 16 ile çarpıp veriyor

    int blok = 5;
    t = simdiMs();
    StereoSGBM::create(0, FARK_SAYISI, blok, 8 * blok * blok, 32 * blok * blok, 1, 0, 10, 100, 2)->compute(sol, sag, ham);
    cout << "StereoSGBM süre: " << simdiMs() - t << " ms\n";
    ham.convertTo(sgbm, CV_32F, 1.0 / 16);

    hataYaz(bm, "StereoBM");
    hataYaz(sgbm, "StereoSGBM");
    haritaKaydet(bm, "cikti_stereobm.png");
    haritaKaydet(sgbm, "cikti_stereosgbm.png");
    return 0;
}
