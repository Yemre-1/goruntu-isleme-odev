#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

typedef Vec3b (*DonusumFonksiyonu)(Vec3b);

int bol(int sayi, int bit) {
    return (sayi + (1 << (bit - 1))) >> bit;
}

Vec3b bgrRgb(Vec3b p) {
    return Vec3b(p[2], p[1], p[0]);
}

Vec3b bgrGri(Vec3b p) {
    uchar g = bol(p[0] * 3735 + p[1] * 19235 + p[2] * 9798, 15);
    return Vec3b(g, g, g);
}

Vec3b bgrYCrCb(Vec3b p) {
    int b = p[0], g = p[1], r = p[2];
    int Y = bol(b * 1868 + g * 9617 + r * 4899, 14);
    int cr = bol((r - Y) * 11682 + (128 << 14), 14);
    int cb = bol((b - Y) * 9241 + (128 << 14), 14);
    return Vec3b(saturate_cast<uchar>(Y), saturate_cast<uchar>(cr), saturate_cast<uchar>(cb));
}

Vec3b yCrCbBgr(Vec3b p) {
    int Y = p[0], cr = p[1] - 128, cb = p[2] - 128;
    int b = Y + bol(cb * 29049, 14);
    int g = Y + bol(cb * -5636 + cr * -11698, 14);
    int r = Y + bol(cr * 22987, 14);
    return Vec3b(saturate_cast<uchar>(b), saturate_cast<uchar>(g), saturate_cast<uchar>(r));
}

Vec3b bgrHsv(Vec3b p) {
    int b = p[0], g = p[1], r = p[2];
    int v = max(b, max(g, r));
    int fark = v - min(b, min(g, r));
    int s = 0, h = 0;
    if (v > 0) s = bol(fark * cvRound((255 << 12) / (double)v), 12);
    if (fark > 0) {
        if (v == r) h = g - b;
        else if (v == g) h = b - r + 2 * fark;
        else h = r - g + 4 * fark;
        h = bol(h * cvRound((180 << 12) / (6.0 * fark)), 12);
        if (h < 0) h += 180;
    }
    return Vec3b(h, s, v);
}

Mat donustur(const Mat& img, DonusumFonksiyonu f) {
    Mat sonuc(img.size(), CV_8UC3);
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            sonuc.at<Vec3b>(y, x) = f(img.at<Vec3b>(y, x));
    return sonuc;
}

int main() {
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    Mat ycrcb;
    cvtColor(img, ycrcb, COLOR_BGR2YCrCb);

    string adlar[5] = {"BGR_RGB", "BGR_GRI", "BGR_YCrCb", "YCrCb_BGR", "BGR_HSV"};
    DonusumFonksiyonu fonksiyonlar[5] = {bgrRgb, bgrGri, bgrYCrCb, yCrCbBgr, bgrHsv};
    int kodlar[5] = {COLOR_BGR2RGB, COLOR_BGR2GRAY, COLOR_BGR2YCrCb, COLOR_YCrCb2BGR, COLOR_BGR2HSV};

    for (int i = 0; i < 5; i++) {
        Mat giris = i == 3 ? ycrcb : img;
        Mat hazir;
        cvtColor(giris, hazir, kodlar[i]);
        if (hazir.channels() == 1) cvtColor(hazir, hazir, COLOR_GRAY2BGR);

        Mat bizim = donustur(giris, fonksiyonlar[i]);
        cout << adlar[i] << " hata: " << norm(bizim, hazir, NORM_L1) << "\n";
        imwrite("cikti_" + adlar[i] + ".png", bizim);
    }
    return 0;
}
