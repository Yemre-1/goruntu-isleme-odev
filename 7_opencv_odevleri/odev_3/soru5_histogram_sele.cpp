#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

// Her pikselin nxn komşuluğunda 8 seleli histogram çıkarıp en dolu selenin numarasını yazar
Mat seleResmi(const Mat& gri, int n) {
    int yaricap = n / 2;
    Mat sonuc(gri.size(), CV_8UC1);
    for (int y = 0; y < gri.rows; y++) {
        for (int x = 0; x < gri.cols; x++) {
            int hist[8] = {0};
            for (int j = -yaricap; j <= yaricap; j++) {
                for (int i = -yaricap; i <= yaricap; i++) {
                    int yy = y + j, xx = x + i;
                    if (yy < 0 || yy >= gri.rows || xx < 0 || xx >= gri.cols) continue; // resmin dışı
                    hist[gri.at<uchar>(yy, xx) / 32]++; // 256 / 8 = 32, her sele 32 değer
                }
            }
            int enIyi = 0;
            for (int k = 1; k < 8; k++)
                if (hist[k] > hist[enIyi]) enIyi = k;
            sonuc.at<uchar>(y, x) = enIyi;
        }
    }
    return sonuc;
}

int main() {
    system("chcp 65001 > nul");
    Mat gri = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (gri.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    int boyutlar[3] = {3, 7, 15};
    for (int n : boyutlar) {
        Mat sonuc = seleResmi(gri, n) * 32;
        imwrite("cikti_sele_" + to_string(n) + ".png", sonuc);
        cout << n << "x" << n << " komşuluk kaydedildi\n";
    }
    return 0;
}
