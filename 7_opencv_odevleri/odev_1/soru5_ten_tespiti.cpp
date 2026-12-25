#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

bool tenMiRgb(Vec3b p) {
    int b = p[0], g = p[1], r = p[2];
    int enBuyuk = max(r, max(g, b));
    int enKucuk = min(r, min(g, b));
    return r > 95 && g > 40 && b > 20 && enBuyuk - enKucuk > 15 && r - g > 15 && r > b;
}

// OpenCV'de sıra Y, Cr, Cb
bool tenMiYCbCr(Vec3b p) {
    int cr = p[1], cb = p[2];
    return cr >= 133 && cr <= 173 && cb >= 77 && cb <= 127;
}

// OpenCV'de H 0-179 arası. Ten rengi kırmızıya yakın olduğu için iki uca da baktım
bool tenMiHsv(Vec3b p) {
    int h = p[0], s = p[1], v = p[2];
    return (h <= 25 || h >= 170) && s >= 40 && s <= 180 && v >= 60;
}

// donusmus: kontrolün yapıldığı renk uzayındaki resim
void tenBul(const Mat& img, const Mat& donusmus, bool (*tenMi)(Vec3b), string ad) {
    Mat sonuc = img.clone();
    int tenSayisi = 0;
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            if (tenMi(donusmus.at<Vec3b>(y, x)))
                tenSayisi++;
            else
                sonuc.at<Vec3b>(y, x) = Vec3b(0, 0, 255); // tam kırmızı
        }
    }
    cout << ad << ": ten oranı %" << 100.0 * tenSayisi / (img.rows * img.cols) << "\n";
    imwrite("cikti_ten_" + ad + ".bmp", sonuc);
}

int main() {
    system("chcp 65001 > nul");

    Mat img = imread("insan.bmp", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    Mat ycbcr, hsv;
    cvtColor(img, ycbcr, COLOR_BGR2YCrCb);
    cvtColor(img, hsv, COLOR_BGR2HSV);

    tenBul(img, img, tenMiRgb, "RGB");
    tenBul(img, ycbcr, tenMiYCbCr, "YCbCr");
    tenBul(img, hsv, tenMiHsv, "HSV");
    return 0;
}
