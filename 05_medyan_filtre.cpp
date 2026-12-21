#include <opencv2/opencv.hpp>
#include <iostream>
#include <algorithm>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("tuzbiber.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    // 1) OpenCV'nin hazir medyan filtresi
    Mat hazir;
    medianBlur(img, hazir, 5);
    imwrite("cikti_medyan_hazir.png", hazir);

    // 2) kendi 5x5 medyan filtremiz
    Mat sonuc = img.clone();
    for (int y = 2; y < img.rows - 2; y++) {
        for (int x = 2; x < img.cols - 2; x++) {
            int komsu[25];
            int k = 0;
            for (int dy = -2; dy <= 2; dy++) {
                for (int dx = -2; dx <= 2; dx++) {
                    komsu[k] = img.at<uchar>(y + dy, x + dx);
                    k++;
                }
            }
            sort(komsu, komsu + 25);
            sonuc.at<uchar>(y, x) = komsu[12];
        }
    }
    imwrite("cikti_medyan_kendi.png", sonuc);

    // 3) ikisini karsilastir (kenarlar haric)
    int farkli = 0;
    for (int y = 2; y < img.rows - 2; y++) {
        for (int x = 2; x < img.cols - 2; x++) {
            if (hazir.at<uchar>(y, x) != sonuc.at<uchar>(y, x)) farkli++;
        }
    }
    cout << "Farkli piksel sayisi: " << farkli << "\n";
    return 0;
}