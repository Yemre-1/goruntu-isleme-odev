#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

vector<vector<double>> prewittX = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
vector<vector<double>> prewittY = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};
vector<vector<double>> sobelX = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
vector<vector<double>> sobelY = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
vector<vector<double>> laplacian = {{0, 1, 0}, {1, -4, 1}, {0, 1, 0}};

Mat konvolusyon(const Mat& img, const vector<vector<double>>& filtre) {
    int k = filtre.size() / 2;
    Mat sonuc = Mat::zeros(img.size(), CV_32F);
    for (int y = k; y < img.rows - k; y++) {
        for (int x = k; x < img.cols - k; x++) {
            double toplam = 0;
            for (int dy = -k; dy <= k; dy++)
                for (int dx = -k; dx <= k; dx++)
                    toplam += img.at<uchar>(y + dy, x + dx) * filtre[dy + k][dx + k];
            sonuc.at<float>(y, x) = toplam;
        }
    }
    return sonuc;
}

Mat goster(const Mat& g, int kat = 1) {
    Mat sonuc(g.size(), CV_8UC1);
    for (int y = 0; y < g.rows; y++)
        for (int x = 0; x < g.cols; x++)
            sonuc.at<uchar>(y, x) = saturate_cast<uchar>(kat * abs(g.at<float>(y, x)));
    return sonuc;
}

Mat birlestir(const Mat& gx, const Mat& gy) {
    Mat sonuc(gx.size(), CV_32F);
    for (int y = 0; y < gx.rows; y++) {
        for (int x = 0; x < gx.cols; x++) {
            float a = gx.at<float>(y, x);
            float b = gy.at<float>(y, x);
            sonuc.at<float>(y, x) = sqrt(a * a + b * b);
        }
    }
    return sonuc;
}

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

int main() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat yumusak;
    GaussianBlur(img, yumusak, Size(3, 3), 0);
    vector<vector<double>> f = logFiltre(1.0);

    imwrite("cikti_laplacian.png", goster(konvolusyon(yumusak, laplacian), 4));
    imwrite("cikti_laplacian_kenar.png", sifirGecisi(konvolusyon(yumusak, laplacian), 8));
    imwrite("cikti_laplacian_gausssuz.png", goster(konvolusyon(img, laplacian), 4));

    imwrite("cikti_log.png", goster(konvolusyon(img, f), 4));
    imwrite("cikti_log_kenar.png", sifirGecisi(konvolusyon(img, f), 8));
    imwrite("cikti_log_gausslu.png", goster(konvolusyon(yumusak, f), 4));

    imwrite("cikti_prewitt_gausssuz.png", goster(birlestir(konvolusyon(img, prewittX), konvolusyon(img, prewittY))));
    imwrite("cikti_sobel_gausssuz.png", goster(birlestir(konvolusyon(img, sobelX), konvolusyon(img, sobelY))));

    cout << "LoG 7x7 filtre:\n";
    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 7; x++) printf("%7.3f ", f[y][x]);
        printf("\n");
    }
    return 0;
}
