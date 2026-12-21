#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int sinirla(int deger, int enBuyuk) {
    return max(0, min(deger, enBuyuk));
}

Mat gaussFiltre(const Mat& img) {
    int f[5][5] = {
        {2, 4, 5, 4, 2},
        {4, 9, 12, 9, 4},
        {5, 12, 15, 12, 5},
        {4, 9, 12, 9, 4},
        {2, 4, 5, 4, 2}
    };
    Mat sonuc(img.size(), CV_8UC1);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int toplam = 0;
            for (int dy = -2; dy <= 2; dy++)
                for (int dx = -2; dx <= 2; dx++)
                    toplam += img.at<uchar>(sinirla(y + dy, img.rows - 1), sinirla(x + dx, img.cols - 1)) * f[dy + 2][dx + 2];
            sonuc.at<uchar>(y, x) = round(toplam / 159.0);
        }
    }
    return sonuc;
}

void sobelGradyan(const Mat& img, Mat& buyukluk, Mat& aci) {
    int fx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int fy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    buyukluk = Mat::zeros(img.size(), CV_32F);
    aci = Mat::zeros(img.size(), CV_32F);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            int gx = 0, gy = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int p = img.at<uchar>(sinirla(y + dy, img.rows - 1), sinirla(x + dx, img.cols - 1));
                    gx += p * fx[dy + 1][dx + 1];
                    gy += p * fy[dy + 1][dx + 1];
                }
            }
            buyukluk.at<float>(y, x) = sqrt(gx * gx + gy * gy);
            double derece = atan2(gy, gx) * 180 / CV_PI;
            if (derece < 0) derece += 180;
            aci.at<float>(y, x) = derece;
        }
    }
}

Mat nonMaximumSuppression(const Mat& buyukluk, const Mat& aci) {
    Mat sonuc = Mat::zeros(buyukluk.size(), CV_32F);
    for (int y = 1; y < buyukluk.rows - 1; y++) {
        for (int x = 1; x < buyukluk.cols - 1; x++) {
            float d = aci.at<float>(y, x);
            int dy, dx;
            if (d < 22.5 || d >= 157.5) {
                dy = 0;
                dx = 1;
            } else if (d < 67.5) {
                dy = 1;
                dx = 1;
            } else if (d < 112.5) {
                dy = 1;
                dx = 0;
            } else {
                dy = 1;
                dx = -1;
            }
            float p = buyukluk.at<float>(y, x);
            if (p >= buyukluk.at<float>(y + dy, x + dx) && p > buyukluk.at<float>(y - dy, x - dx))
                sonuc.at<float>(y, x) = p;
        }
    }
    return sonuc;
}

Mat hysteresisThresholding(const Mat& ince, double dusuk, double yuksek) {
    Mat sonuc = Mat::zeros(ince.size(), CV_8UC1);
    vector<Point> liste;
    for (int y = 0; y < ince.rows; y++) {
        for (int x = 0; x < ince.cols; x++) {
            if (ince.at<float>(y, x) > yuksek) {
                sonuc.at<uchar>(y, x) = 255;
                liste.push_back(Point(x, y));
            }
        }
    }
    while (!liste.empty()) {
        Point p = liste.back();
        liste.pop_back();
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                int y = p.y + dy, x = p.x + dx;
                if (y < 0 || x < 0 || y >= ince.rows || x >= ince.cols) continue;
                if (sonuc.at<uchar>(y, x) == 0 && ince.at<float>(y, x) > dusuk) {
                    sonuc.at<uchar>(y, x) = 255;
                    liste.push_back(Point(x, y));
                }
            }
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

    Mat yumusak = gaussFiltre(img);
    Mat buyukluk, aci;
    sobelGradyan(yumusak, buyukluk, aci);
    Mat ince = nonMaximumSuppression(buyukluk, aci);
    Mat kenar = hysteresisThresholding(ince, 50, 100);

    Mat sobelResim, inceResim;
    buyukluk.convertTo(sobelResim, CV_8U);
    ince.convertTo(inceResim, CV_8U);
    imwrite("cikti_canny_1_gauss.png", yumusak);
    imwrite("cikti_canny_2_sobel.png", sobelResim);
    imwrite("cikti_canny_3_nms.png", inceResim);
    imwrite("cikti_canny_4_sonuc.png", kenar);

    Mat hazir;
    Canny(yumusak, hazir, 50, 100, 3, true);
    int farkli = countNonZero(kenar != hazir);
    cout << "Bizim kenar pikseli: " << countNonZero(kenar) << "\n";
    cout << "OpenCV kenar pikseli: " << countNonZero(hazir) << "\n";
    cout << "Farkli piksel: " << farkli << " / " << img.rows * img.cols << "\n";
    return 0;
}
