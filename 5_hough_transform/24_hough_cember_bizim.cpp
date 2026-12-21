#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

const int ACI = 360;
const int R_MIN = 15;
const int R_MAX = 100;
const int R_SAYI = R_MAX - R_MIN + 1;
float sinler[ACI], cosler[ACI];

void tabloHazirla() {
    for (int i = 0; i < ACI; i++) {
        sinler[i] = sin(i * CV_PI / 180);
        cosler[i] = cos(i * CV_PI / 180);
    }
}

vector<int> oylama(const Mat& kenar) {
    vector<int> oy(R_SAYI * kenar.rows * kenar.cols, 0);
    for (int y = 0; y < kenar.rows; y++) {
        for (int x = 0; x < kenar.cols; x++) {
            if (kenar.at<uchar>(y, x) == 0) continue;
            for (int r = R_MIN; r <= R_MAX; r++) {
                for (int i = 0; i < ACI; i++) {
                    int a = cvRound(x - r * cosler[i]);
                    int b = cvRound(y - r * sinler[i]);
                    if (a < 0 || b < 0 || a >= kenar.cols || b >= kenar.rows) continue;
                    oy[((r - R_MIN) * kenar.rows + b) * kenar.cols + a]++;
                }
            }
        }
    }
    return oy;
}

vector<Vec4i> cemberBul(vector<int> oy, int satir, int sutun, int esik) {
    vector<Vec4i> cemberler;
    while (true) {
        int enCok = max_element(oy.begin(), oy.end()) - oy.begin();
        if (oy[enCok] < esik) break;
        int r = enCok / (satir * sutun);
        int b = enCok / sutun % satir;
        int a = enCok % sutun;
        cemberler.push_back(Vec4i(a, b, r + R_MIN, oy[enCok]));
        for (int k = max(0, r - 8); k <= min(R_SAYI - 1, r + 8); k++)
            for (int y = max(0, b - 10); y <= min(satir - 1, b + 10); y++)
                for (int x = max(0, a - 10); x <= min(sutun - 1, a + 10); x++)
                    oy[(k * satir + y) * sutun + x] = 0;
    }
    return cemberler;
}

int main() {
    Mat img = imread("cemberler.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat yumusak, kenar;
    GaussianBlur(img, yumusak, Size(5, 5), 0);
    Canny(yumusak, kenar, 80, 160);

    tabloHazirla();
    vector<int> oy = oylama(kenar);
    vector<Vec4i> cemberler = cemberBul(oy, img.rows, img.cols, 130);

    Mat sonuc;
    cvtColor(img, sonuc, COLOR_GRAY2BGR);
    for (Vec4i c : cemberler) {
        cout << "merkez (" << c[0] << ", " << c[1] << ") yaricap " << c[2] << " oy " << c[3] << "\n";
        circle(sonuc, Point(c[0], c[1]), c[2], Scalar(0, 0, 255), 2);
        circle(sonuc, Point(c[0], c[1]), 2, Scalar(0, 255, 0), FILLED);
    }
    imwrite("cikti_hough_cember_bizim.png", sonuc);
    return 0;
}
