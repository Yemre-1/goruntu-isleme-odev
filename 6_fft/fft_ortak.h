#include <opencv2/opencv.hpp>
#include <iostream>
#include <complex>
using namespace std;
using namespace cv;

typedef complex<double> Karmasik;

void sinusDoldur(vector<double>& v, double genlik, double frekans, double faz) {
    int n = v.size();
    for (int i = 0; i < n; i++) v[i] = genlik * sin(2 * CV_PI * frekans * i / n + faz);
}

vector<double> gurultuEkle(const vector<double>& v, double oran, RNG& rastgele) {
    double genlik = 0;
    for (double d : v) genlik = max(genlik, abs(d));
    vector<double> sonuc = v;
    for (double& d : sonuc) d += rastgele.uniform(-1.0, 1.0) * genlik * oran;
    return sonuc;
}

vector<Karmasik> dft1(const vector<Karmasik>& v, bool ters) {
    int n = v.size();
    double isaret = ters ? 1 : -1;
    vector<double> c(n), s(n);
    for (int i = 0; i < n; i++) {
        c[i] = cos(2 * CV_PI * i / n);
        s[i] = isaret * sin(2 * CV_PI * i / n);
    }
    vector<Karmasik> sonuc(n);
    for (int k = 0; k < n; k++) {
        double re = 0, im = 0;
        for (int i = 0; i < n; i++) {
            int j = (long long)k * i % n;
            re += v[i].real() * c[j] - v[i].imag() * s[j];
            im += v[i].real() * s[j] + v[i].imag() * c[j];
        }
        if (ters) {
            re /= n;
            im /= n;
        }
        sonuc[k] = Karmasik(re, im);
    }
    return sonuc;
}

typedef vector<vector<Karmasik>> Matris;

Matris dft2(Matris m, bool ters) {
    int satir = m.size(), sutun = m[0].size();
    for (int y = 0; y < satir; y++) m[y] = dft1(m[y], ters);
    for (int x = 0; x < sutun; x++) {
        vector<Karmasik> v(satir);
        for (int y = 0; y < satir; y++) v[y] = m[y][x];
        v = dft1(v, ters);
        for (int y = 0; y < satir; y++) m[y][x] = v[y];
    }
    return m;
}

Matris resimDft(const Mat& img) {
    Matris m(img.rows, vector<Karmasik>(img.cols));
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            m[y][x] = img.at<uchar>(y, x);
    return dft2(m, false);
}

Mat resmeDon(const Matris& harmonik, double ekle = 0) {
    Matris m = dft2(harmonik, true);
    Mat img(m.size(), m[0].size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            img.at<uchar>(y, x) = saturate_cast<uchar>(m[y][x].real() + ekle);
    return img;
}

double merkezeUzaklik(int y, int x, int satir, int sutun) {
    int fy = min(y, satir - y);
    int fx = min(x, sutun - x);
    return sqrt(fy * fy + fx * fx);
}

Mat harmonikResmi(const Matris& m) {
    int satir = m.size(), sutun = m[0].size();
    double enBuyuk = log(1 + abs(m[0][0]));
    Mat img(satir, sutun, CV_8UC1);
    for (int y = 0; y < satir; y++)
        for (int x = 0; x < sutun; x++)
            img.at<uchar>((y + satir / 2) % satir, (x + sutun / 2) % sutun) = saturate_cast<uchar>(255 * log(1 + abs(m[y][x])) / enBuyuk);
    return img;
}

Mat gaussGurultu(const Mat& img, double kuvvet, RNG& rastgele) {
    Mat sonuc = img.clone();
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            sonuc.at<uchar>(y, x) = saturate_cast<uchar>(img.at<uchar>(y, x) + rastgele.gaussian(kuvvet));
    return sonuc;
}

Mat tuzBiberGurultu(const Mat& img, double oran, RNG& rastgele) {
    Mat sonuc = img.clone();
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            double zar = rastgele.uniform(0.0, 1.0);
            if (zar < oran / 2) sonuc.at<uchar>(y, x) = 0;
            else if (zar < oran) sonuc.at<uchar>(y, x) = 255;
        }
    }
    return sonuc;
}

double zncc(const Mat& a, const Mat& b) {
    double ortA = mean(a)[0], ortB = mean(b)[0];
    double ust = 0, altA = 0, altB = 0;
    for (int y = 0; y < a.rows; y++) {
        for (int x = 0; x < a.cols; x++) {
            double fa = a.at<uchar>(y, x) - ortA;
            double fb = b.at<uchar>(y, x) - ortB;
            ust += fa * fb;
            altA += fa * fa;
            altB += fb * fb;
        }
    }
    return ust / sqrt(altA * altB);
}

Mat resimOku() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        exit(1);
    }
    resize(img, img, Size(256, 256), 0, 0, INTER_AREA);
    return img;
}

Mat sinyalCiz(const vector<double>& v, string baslik) {
    Mat resim(220, 1024, CV_8UC3, Scalar(255, 255, 255));
    double enBuyuk = 1e-9;
    for (double d : v) enBuyuk = max(enBuyuk, abs(d));
    line(resim, Point(0, 120), Point(1023, 120), Scalar(200, 200, 200));
    for (int i = 1; i < (int)v.size(); i++) {
        Point p1((i - 1) * 1024 / v.size(), 120 - v[i - 1] / enBuyuk * 90);
        Point p2(i * 1024 / v.size(), 120 - v[i] / enBuyuk * 90);
        line(resim, p1, p2, Scalar(200, 0, 0), 1, LINE_AA);
    }
    putText(resim, baslik + "  (en buyuk " + format("%.1f", enBuyuk) + ")", Point(8, 18), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0));
    return resim;
}

Mat harmonikCiz(const vector<double>& genlikler, int adet, string baslik) {
    Mat resim(220, 1024, CV_8UC3, Scalar(255, 255, 255));
    double enBuyuk = 1e-9;
    for (int i = 0; i < adet; i++) enBuyuk = max(enBuyuk, genlikler[i]);
    int en = 1024 / adet;
    for (int i = 0; i < adet; i++) {
        int boy = genlikler[i] / enBuyuk * 160;
        rectangle(resim, Point(i * en, 195 - boy), Point(i * en + max(1, en - 3), 195), Scalar(0, 0, 200), FILLED);
        if (i % 10 == 0) putText(resim, to_string(i), Point(i * en, 212), FONT_HERSHEY_SIMPLEX, 0.4, Scalar(0, 0, 0));
    }
    putText(resim, baslik + "  (en buyuk " + format("%.1f", enBuyuk) + ")", Point(8, 18), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0));
    return resim;
}
