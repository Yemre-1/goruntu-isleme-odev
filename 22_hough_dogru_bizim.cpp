#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

const int ACI = 180;
float sinler[ACI], cosler[ACI];

void tabloHazirla() {
    for (int i = 0; i < ACI; i++) {
        sinler[i] = sin(i * CV_PI / ACI);
        cosler[i] = cos(i * CV_PI / ACI);
    }
}

Mat oylama(const Mat& kenar, int maxRo) {
    Mat oy = Mat::zeros(ACI, 2 * maxRo + 1, CV_32S);
    for (int y = 0; y < kenar.rows; y++) {
        for (int x = 0; x < kenar.cols; x++) {
            if (kenar.at<uchar>(y, x) == 0) continue;
            for (int i = 0; i < ACI; i++) {
                int ro = cvRound(x * cosler[i] + y * sinler[i]);
                oy.at<int>(i, ro + maxRo)++;
            }
        }
    }
    return oy;
}

vector<Vec3i> dogruBul(const Mat& oy, int maxRo, int esik) {
    vector<Vec3i> dogrular;
    for (int i = 0; i < oy.rows; i++) {
        for (int j = 1; j < oy.cols - 1; j++) {
            int p = oy.at<int>(i, j);
            if (p <= esik) continue;
            int ust = i > 0 ? oy.at<int>(i - 1, j) : 0;
            int alt = i < oy.rows - 1 ? oy.at<int>(i + 1, j) : 0;
            if (p > oy.at<int>(i, j - 1) && p >= oy.at<int>(i, j + 1) && p > ust && p >= alt)
                dogrular.push_back(Vec3i(j - maxRo, i, p));
        }
    }
    return dogrular;
}

int main() {
    Mat img = imread("xray/pngImg_36.jpg", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat gri, kenar;
    cvtColor(img, gri, COLOR_BGR2GRAY);
    GaussianBlur(gri, gri, Size(5, 5), 0);
    Canny(gri, kenar, 100, 200);

    tabloHazirla();
    int maxRo = ceil(sqrt(img.rows * img.rows + img.cols * img.cols));
    Mat oy = oylama(kenar, maxRo);

    double enCok;
    minMaxLoc(oy, nullptr, &enCok);
    Mat oyResim;
    oy.convertTo(oyResim, CV_8U, 800.0 / enCok);
    imwrite("cikti_hough_oylama.png", oyResim);
    cout << "En yuksek oy: " << enCok << "\n";

    int esik = 150;
    vector<Vec3i> dogrular = dogruBul(oy, maxRo, esik);
    for (Vec3i d : dogrular) {
        double c = cosler[d[1]], s = sinler[d[1]];
        Point p1(cvRound(d[0] * c - 2000 * s), cvRound(d[0] * s + 2000 * c));
        Point p2(cvRound(d[0] * c + 2000 * s), cvRound(d[0] * s - 2000 * c));
        line(img, p1, p2, Scalar(0, 0, 255), 1);
    }
    imwrite("cikti_hough_dogru_bizim.png", img);

    vector<Vec2f> hazir;
    HoughLines(kenar, hazir, 1, CV_PI / 180, esik);
    int ayni = 0;
    for (Vec2f h : hazir)
        for (Vec3i d : dogrular)
            if (cvRound(h[0]) == d[0] && cvRound(h[1] * 180 / CV_PI) == d[1]) ayni++;
    cout << "Bizim: " << dogrular.size() << " dogru, OpenCV: " << hazir.size() << " dogru, ayni olan: " << ayni << "\n";
    return 0;
}
