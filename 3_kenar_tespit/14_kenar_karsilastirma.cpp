#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>
using namespace std;
using namespace cv;

vector<vector<double>> logFiltre(double sigma) {
    vector<vector<double>> f(7, vector<double>(7));
    double toplam = 0;
    for (int y = -3; y <= 3; y++) {
        for (int x = -3; x <= 3; x++) {
            double r = (x * x + y * y) / (2 * sigma * sigma);
            f[y + 3][x + 3] = -(1 - r) * exp(-r) / (CV_PI * pow(sigma, 4));
            toplam += f[y + 3][x + 3];
        }
    }
    for (int y = 0; y < 7; y++)
        for (int x = 0; x < 7; x++)
            f[y][x] -= toplam / 49;
    return f;
}

Mat sifirGecisi(const Mat& g, double esik) {
    Mat sonuc = Mat::zeros(g.size(), CV_8UC1);
    for (int y = 0; y < g.rows - 1; y++) {
        for (int x = 0; x < g.cols - 1; x++) {
            float p = g.at<float>(y, x);
            float sag = g.at<float>(y, x + 1);
            float alt = g.at<float>(y + 1, x);
            if ((p * sag < 0 && abs(p - sag) > esik) || (p * alt < 0 && abs(p - alt) > esik))
                sonuc.at<uchar>(y, x) = 255;
        }
    }
    return sonuc;
}

Mat filtrele(const Mat& img, const vector<vector<double>>& f) {
    int n = f.size();
    Mat cekirdek(n, n, CV_32F);
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++)
            cekirdek.at<float>(y, x) = f[y][x];
    Mat sonuc;
    filter2D(img, sonuc, CV_32F, cekirdek);
    return sonuc;
}

string adlar[5] = {"Prewitt", "Sobel", "Laplacian", "LoG", "Canny"};

Mat kenarBul(const Mat& img, int yontem, double esik, bool gauss) {
    Mat g = img.clone();
    if (gauss) GaussianBlur(img, g, Size(5, 5), 0);

    Mat kenar;
    if (yontem == 0 || yontem == 1) {
        double m = yontem == 0 ? 1 : 2;
        Mat gx = filtrele(g, {{-1, 0, 1}, {-m, 0, m}, {-1, 0, 1}});
        Mat gy = filtrele(g, {{-1, -m, -1}, {0, 0, 0}, {1, m, 1}});
        Mat buyukluk;
        magnitude(gx, gy, buyukluk);
        kenar = buyukluk > esik;
    }
    if (yontem == 2) kenar = sifirGecisi(filtrele(g, {{0, 1, 0}, {1, -4, 1}, {0, 1, 0}}), esik);
    if (yontem == 3) kenar = sifirGecisi(filtrele(g, logFiltre(1.0)), esik);
    if (yontem == 4) Canny(g, kenar, esik / 2, esik, 3, true);
    return kenar;
}

double f1Hesapla(const Mat& kenar, const Mat& gercek) {
    Mat kenarGenis, gercekGenis;
    dilate(kenar, kenarGenis, Mat::ones(3, 3, CV_8U));
    dilate(gercek, gercekGenis, Mat::ones(3, 3, CV_8U));
    if (countNonZero(kenar) == 0) return 0;
    double kesinlik = (double)countNonZero(kenar & gercekGenis) / countNonZero(kenar);
    double duyarlilik = (double)countNonZero(gercek & kenarGenis) / countNonZero(gercek);
    if (kesinlik + duyarlilik == 0) return 0;
    return 2 * kesinlik * duyarlilik / (kesinlik + duyarlilik);
}

int main() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    Mat yumusak, canny;
    GaussianBlur(img, yumusak, Size(5, 5), 0);
    Canny(yumusak, canny, 50, 100, 3, true);
    imwrite("cikti_canny_opencv.png", canny);

    Mat temiz(400, 400, CV_8UC1, Scalar(60));
    rectangle(temiz, Rect(40, 40, 130, 100), Scalar(130), FILLED);
    circle(temiz, Point(280, 110), 65, Scalar(180), FILLED);
    vector<Point> ucgen = {Point(60, 350), Point(200, 210), Point(340, 340)};
    fillConvexPoly(temiz, ucgen, Scalar(110));

    Mat gercek = Mat::zeros(temiz.size(), CV_8UC1);
    for (int y = 0; y < 399; y++)
        for (int x = 0; x < 399; x++)
            if (temiz.at<uchar>(y, x) != temiz.at<uchar>(y, x + 1) || temiz.at<uchar>(y, x) != temiz.at<uchar>(y + 1, x))
                gercek.at<uchar>(y, x) = 255;

    RNG rastgele(1);
    Mat test = temiz.clone();
    for (int y = 0; y < 400; y++)
        for (int x = 0; x < 400; x++)
            test.at<uchar>(y, x) = saturate_cast<uchar>(temiz.at<uchar>(y, x) + rastgele.gaussian(12));
    imwrite("test_sekiller.png", test);
    imwrite("test_gercek_kenar.png", gercek);

    cout << "DOGRULUK (en iyi esikteki F1)\n";
    for (int i = 0; i < 5; i++) {
        for (int gauss = 0; gauss < 2; gauss++) {
            double enIyi = 0, enIyiEsik = 0;
            for (double esik = 2; esik <= 500; esik += 2) {
                double f1 = f1Hesapla(kenarBul(test, i, esik, gauss), gercek);
                if (f1 > enIyi) {
                    enIyi = f1;
                    enIyiEsik = esik;
                }
            }
            cout << adlar[i] << (gauss ? " gausslu " : " gausssuz ") << "F1: " << enIyi << " esik: " << enIyiEsik << "\n";
            if (gauss) imwrite("test_" + adlar[i] + ".png", kenarBul(test, i, enIyiEsik, true));
        }
    }

    cout << "SURE (gausslu, 200 tekrar ortalamasi, " << img.cols << "x" << img.rows << ")\n";
    for (int i = 0; i < 5; i++) {
        kenarBul(img, i, 60, true);
        auto t1 = chrono::steady_clock::now();
        for (int j = 0; j < 200; j++) kenarBul(img, i, 60, true);
        auto t2 = chrono::steady_clock::now();
        cout << adlar[i] << ": " << chrono::duration<double, milli>(t2 - t1).count() / 200 << " ms\n";
    }
    return 0;
}
