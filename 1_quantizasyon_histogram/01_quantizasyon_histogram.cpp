// Odev 1: Quantizasyon ve Histogram
#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace cv;

// Degeri 0-255 arasinda tutar
int sinirla(int deger) {
    if (deger < 0) return 0;
    if (deger > 255) return 255;
    return deger;
}

// Goruntunun 4 parcasindan birini verir (0: sol ust, 1: sag ust, 2: sol alt, 3: sag alt)
Rect parcaBul(int no, int satir, int sutun) {
    int ortaY = satir / 2;
    int ortaX = sutun / 2;
    if (no == 0) return Rect(0, 0, ortaX, ortaY);
    if (no == 1) return Rect(ortaX, 0, sutun - ortaX, ortaY);
    if (no == 2) return Rect(0, ortaY, ortaX, satir - ortaY);
    return Rect(ortaX, ortaY, sutun - ortaX, satir - ortaY);
}

// Bir parcanin parlakligini degistirir
void parlaklikDegistir(const Mat& giris, Mat& cikis, Rect r, int miktar) {
    for (int y = r.y; y < r.y + r.height; y++) {
        for (int x = r.x; x < r.x + r.width; x++) {
            cikis.at<uchar>(y, x) = sinirla(giris.at<uchar>(y, x) + miktar);
        }
    }
}

// Bir parcanin histogramini hesaplar
void histogramHesapla(const Mat& giris, Rect r, int hist[256]) {
    for (int i = 0; i < 256; i++) hist[i] = 0;
    for (int y = r.y; y < r.y + r.height; y++) {
        for (int x = r.x; x < r.x + r.width; x++) {
            hist[giris.at<uchar>(y, x)]++;
        }
    }
}

int miktarlar[4] = {20, 50, -30, -60};

void parlaklikTek(const Mat& giris, Mat& cikis) {
    for (int i = 0; i < 4; i++) {
        parlaklikDegistir(giris, cikis, parcaBul(i, giris.rows, giris.cols), miktarlar[i]);
    }
}

void parlaklikDort(const Mat& giris, Mat& cikis) {
    thread t[4];
    for (int i = 0; i < 4; i++) {
        Rect r = parcaBul(i, giris.rows, giris.cols);
        t[i] = thread(parlaklikDegistir, cref(giris), ref(cikis), r, miktarlar[i]);
    }
    for (int i = 0; i < 4; i++) t[i].join();
}

void histogramTek(const Mat& giris, int hist[256]) {
    histogramHesapla(giris, Rect(0, 0, giris.cols, giris.rows), hist);
}

void histogramDort(const Mat& giris, int hist[256]) {
    int parcaHist[4][256];
    thread t[4];
    for (int i = 0; i < 4; i++) {
        Rect r = parcaBul(i, giris.rows, giris.cols);
        t[i] = thread(histogramHesapla, cref(giris), r, parcaHist[i]);
    }
    for (int i = 0; i < 4; i++) t[i].join();

    // 4 histogrami topla
    for (int j = 0; j < 256; j++) {
        hist[j] = parcaHist[0][j] + parcaHist[1][j] + parcaHist[2][j] + parcaHist[3][j];
    }
}

// Histogrami resim olarak cizer
Mat histogramCiz(int hist[256]) {
    int enBuyuk = 1;
    for (int i = 0; i < 256; i++) enBuyuk = max(enBuyuk, hist[i]);
    Mat resim(300, 512, CV_8UC1, Scalar(255));
    for (int i = 0; i < 256; i++) {
        int boy = 280 * log(1 + hist[i]) / log(1 + enBuyuk);
        if (boy > 0) rectangle(resim, Rect(i * 2, 300 - boy, 2, boy), Scalar(0), FILLED);
    }
    return resim;
}

int seviyeSay(const Mat& g) {
    int hist[256];
    histogramTek(g, hist);
    int sayi = 0;
    for (int i = 0; i < 256; i++) if (hist[i] > 0) sayi++;
    return sayi;
}

double simdi() {
    // milisaniye
    return chrono::duration<double, milli>(chrono::steady_clock::now().time_since_epoch()).count();
}

// 1 thread ve 4 thread surelerini olcer, ortalamalarini yazar
void sureKarsilastir(const Mat& g, int tekrar) {
    Mat cikis(g.size(), CV_8UC1);
    int hist[256];
    double p1 = 0, p4 = 0, h1 = 0, h4 = 0;

    parlaklikTek(g, cikis);
    parlaklikDort(g, cikis);
    histogramTek(g, hist);
    histogramDort(g, hist);

    for (int i = 0; i < tekrar; i++) {
        double t0 = simdi();
        parlaklikTek(g, cikis);
        double t1 = simdi();
        parlaklikDort(g, cikis);
        double t2 = simdi();
        histogramTek(g, hist);
        double t3 = simdi();
        histogramDort(g, hist);
        double t4 = simdi();
        p1 += t1 - t0;
        p4 += t2 - t1;
        h1 += t3 - t2;
        h4 += t4 - t3;
    }
    cout << "Boyut: " << g.cols << "x" << g.rows << " (" << tekrar << " tekrar ortalamasi)\n";
    cout << "  Parlaklik  1 thread: " << p1 / tekrar << " ms, 4 thread: " << p4 / tekrar << " ms\n";
    cout << "  Histogram  1 thread: " << h1 / tekrar << " ms, 4 thread: " << h4 / tekrar << " ms\n";
}

void bilgiYaz(string ad, const Mat& g) {
    Scalar ort, sapma;
    double enKucuk, enBuyuk;
    meanStdDev(g, ort, sapma);
    minMaxLoc(g, &enKucuk, &enBuyuk);
    cout << ad << " ortalama: " << ort[0] << ", std sapma: " << sapma[0]
         << ", min: " << enKucuk << ", max: " << enBuyuk << "\n";
}

int main() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Goruntu okunamadi\n";
        return 1;
    }
    imwrite("cikti_gri.png", img);

    // 1) 8-bit -> 6-bit
    cout << "--- 1) Quantizasyon ---\n";
    Mat q6(img.size(), CV_8UC1);
    Mat q6Goster(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            q6.at<uchar>(y, x) = img.at<uchar>(y, x) / 4;       // 0-63
            q6Goster.at<uchar>(y, x) = q6.at<uchar>(y, x) * 4;  // ekranda gostermek icin
        }
    }
    cout << "8-bit seviye sayisi: " << seviyeSay(img) << "\n";
    cout << "6-bit seviye sayisi: " << seviyeSay(q6) << "\n";
    imwrite("cikti_6bit.png", q6Goster);

    // 2) 4 parca, 4 thread, farkli parlaklik
    cout << "--- 2) 4 thread ile parlaklik ---\n";
    Mat tek(img.size(), CV_8UC1);
    Mat dort(img.size(), CV_8UC1);
    parlaklikTek(img, tek);
    parlaklikDort(img, dort);
    cout << "1 ve 4 thread sonucu ayni mi: " << (norm(tek, dort, NORM_L1) == 0 ? "evet" : "hayir") << "\n";
    imwrite("cikti_parlaklik.png", dort);

    // 4) 4 thread ile histogram
    cout << "--- 4) 4 thread ile histogram ---\n";
    int hist1[256], hist4[256];
    histogramTek(img, hist1);
    histogramDort(img, hist4);
    bool ayni = true;
    int toplam = 0;
    for (int i = 0; i < 256; i++) {
        if (hist1[i] != hist4[i]) ayni = false;
        toplam += hist4[i];
    }
    cout << "1 ve 4 thread histogrami ayni mi: " << (ayni ? "evet" : "hayir") << "\n";
    cout << "Histogram toplami: " << toplam << ", piksel sayisi: " << img.rows * img.cols << "\n";
    imwrite("cikti_histogram.png", histogramCiz(hist4));

    // 3) ve 5) sure karsilastirma
    cout << "--- 3) ve 5) Sure karsilastirma ---\n";
    sureKarsilastir(img, 200);
    Mat buyuk;
    resize(img, buyuk, Size(), 10, 10);  // buyuk goruntude de deneyelim
    sureKarsilastir(buyuk, 20);

    // 6) 0.75 ile carpma ve 20 ekleme
    cout << "--- 6) 0.75*p ve 0.75*p + 20 ---\n";
    Mat a(img.size(), CV_8UC1);
    Mat b(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int p = img.at<uchar>(y, x);
            a.at<uchar>(y, x) = sinirla(0.75 * p);
            b.at<uchar>(y, x) = sinirla(0.75 * p + 20);
        }
    }
    bilgiYaz("Orijinal   ", img);
    bilgiYaz("0.75*p     ", a);
    bilgiYaz("0.75*p + 20", b);
    imwrite("cikti_075.png", a);
    imwrite("cikti_075_arti20.png", b);
    return 0;
}
