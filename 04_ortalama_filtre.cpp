#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("gurultulu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    // 3x3 ortalama filtresi
    double filtre[3][3] = {
        {1 / 9.0, 1 / 9.0, 1 / 9.0},
        {1 / 9.0, 1 / 9.0, 1 / 9.0},
        {1 / 9.0, 1 / 9.0, 1 / 9.0}
    };

    Mat sonuc = img.clone();
    for (int y = 1; y < img.rows - 1; y++) {
        for (int x = 1; x < img.cols - 1; x++) {
            double toplam = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    toplam += img.at<uchar>(y + dy, x + dx) * filtre[dy + 1][dx + 1];
                }
            }
            sonuc.at<uchar>(y, x) = round(toplam);
        }
    }

    imwrite("cikti_ortalama.png", sonuc);
    return 0;
}