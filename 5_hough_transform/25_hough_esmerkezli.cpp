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

bool uygunKenar(const Mat& kenar, const Mat& yon, int y, int x, int aci) {
    if (y < 0 || x < 0 || y >= kenar.rows || x >= kenar.cols) return false;
    if (kenar.at<uchar>(y, x) == 0) return false;
    int fark = abs(yon.at<int>(y, x) - aci % 180);
    return min(fark, 180 - fark) <= 10;
}

int esBul(const Mat& kenar, const Mat& yon, int y, int x, int aci, int isaret) {
    for (int d = 8; d <= R_MAX - R_MIN; d++) {
        int x2 = cvRound(x + isaret * d * cosler[aci]);
        int y2 = cvRound(y + isaret * d * sinler[aci]);
        if (uygunKenar(kenar, yon, y2, x2, aci)) return d;
    }
    return 10000;
}

vector<int> oylama(const Mat& kenar, const Mat& yon) {
    vector<int> oy(R_SAYI * kenar.rows * kenar.cols, 0);
    for (int y = 0; y < kenar.rows; y++) {
        for (int x = 0; x < kenar.cols; x++) {
            if (kenar.at<uchar>(y, x) == 0) continue;
            for (int i = 0; i < ACI; i++) {
                int disari = esBul(kenar, yon, y, x, i, 1);
                int iceri = esBul(kenar, yon, y, x, i, -1);
                for (int r = R_MIN; r <= R_MAX; r++) {
                    bool esVar = r + disari <= R_MAX || r - iceri >= R_MIN;
                    if (!esVar) continue;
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
    Mat img = imread("esmerkezli.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat yumusak, kenar, gx, gy;
    GaussianBlur(img, yumusak, Size(5, 5), 0);
    Canny(yumusak, kenar, 80, 160);
    Sobel(yumusak, gx, CV_32F, 1, 0);
    Sobel(yumusak, gy, CV_32F, 0, 1);

    Mat yon(img.size(), CV_32S);
    for (int y = 0; y < img.rows; y++)
        for (int x = 0; x < img.cols; x++)
            yon.at<int>(y, x) = (cvRound(atan2(gy.at<float>(y, x), gx.at<float>(y, x)) * 180 / CV_PI) + 360) % 180;

    tabloHazirla();
    vector<int> oy = oylama(kenar, yon);
    vector<Vec4i> cemberler = cemberBul(oy, img.rows, img.cols, 130);

    Mat sonuc;
    cvtColor(img, sonuc, COLOR_GRAY2BGR);
    for (Vec4i c : cemberler) {
        cout << "merkez (" << c[0] << ", " << c[1] << ") yaricap " << c[2] << " oy " << c[3] << "\n";
        circle(sonuc, Point(c[0], c[1]), c[2], Scalar(0, 0, 255), 2);
        circle(sonuc, Point(c[0], c[1]), 2, Scalar(0, 255, 0), FILLED);
    }
    imwrite("cikti_hough_esmerkezli.png", sonuc);
    return 0;
}
