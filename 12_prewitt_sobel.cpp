#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

vector<vector<double>> prewittX = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
vector<vector<double>> prewittY = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};
vector<vector<double>> sobelX = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
vector<vector<double>> sobelY = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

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

Mat goster(const Mat& g) {
    Mat sonuc(g.size(), CV_8UC1);
    for (int y = 0; y < g.rows; y++)
        for (int x = 0; x < g.cols; x++)
            sonuc.at<uchar>(y, x) = saturate_cast<uchar>(abs(g.at<float>(y, x)));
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

int main() {
    Mat img = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat yumusak;
    GaussianBlur(img, yumusak, Size(3, 3), 0);

    Mat px = konvolusyon(yumusak, prewittX);
    Mat py = konvolusyon(yumusak, prewittY);
    Mat sx = konvolusyon(yumusak, sobelX);
    Mat sy = konvolusyon(yumusak, sobelY);
    Mat p = birlestir(px, py);
    Mat s = birlestir(sx, sy);

    imwrite("cikti_prewitt_x.png", goster(px));
    imwrite("cikti_prewitt_y.png", goster(py));
    imwrite("cikti_prewitt.png", goster(p));
    imwrite("cikti_sobel_x.png", goster(sx));
    imwrite("cikti_sobel_y.png", goster(sy));
    imwrite("cikti_sobel.png", goster(s));

    double pMax, sMax;
    minMaxLoc(p, nullptr, &pMax);
    minMaxLoc(s, nullptr, &sMax);
    cout << "Prewitt ortalama: " << mean(p)[0] << ", en buyuk: " << pMax << "\n";
    cout << "Sobel   ortalama: " << mean(s)[0] << ", en buyuk: " << sMax << "\n";
    return 0;
}
