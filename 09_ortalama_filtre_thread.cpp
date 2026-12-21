#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;
using namespace cv;

void ortalama(const Mat& img, Mat& sonuc, int bas, int son) {
    double filtre[3][3] = {
        {1 / 9.0, 1 / 9.0, 1 / 9.0},
        {1 / 9.0, 1 / 9.0, 1 / 9.0},
        {1 / 9.0, 1 / 9.0, 1 / 9.0}
    };
    for (int y = max(bas, 1); y < min(son, img.rows - 1); y++) {
        for (int x = 1; x < img.cols - 1; x++) {
            double toplam = 0;
            for (int dy = -1; dy <= 1; dy++)
                for (int dx = -1; dx <= 1; dx++)
                    toplam += img.at<uchar>(y + dy, x + dx) * filtre[dy + 1][dx + 1];
            sonuc.at<uchar>(y, x) = round(toplam);
        }
    }
}

void islem(const Mat& img, Mat& sonuc, int n) {
    thread t[4];
    for (int i = 0; i < n; i++)
        t[i] = thread(ortalama, cref(img), ref(sonuc), i * img.rows / n, (i + 1) * img.rows / n);
    for (int i = 0; i < n; i++) t[i].join();
}

double sureOlc(const Mat& img, int n, int tekrar) {
    Mat sonuc = img.clone();
    islem(img, sonuc, n);
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < tekrar; i++) islem(img, sonuc, n);
    auto t2 = chrono::steady_clock::now();
    return chrono::duration<double, milli>(t2 - t1).count() / tekrar;
}

void yazdir(const Mat& img, int tekrar) {
    cout << img.cols << "x" << img.rows << "\n";
    cout << "  1 thread: " << sureOlc(img, 1, tekrar) << " ms\n";
    cout << "  4 thread: " << sureOlc(img, 4, tekrar) << " ms\n";
}

int main() {
    Mat img = imread("gurultulu.png", IMREAD_GRAYSCALE);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }

    Mat tek = img.clone();
    Mat dort = img.clone();
    islem(img, tek, 1);
    islem(img, dort, 4);
    imwrite("cikti_ortalama_thread.png", dort);
    cout << "Sonuclar ayni mi: " << (norm(tek, dort, NORM_L1) == 0 ? "evet" : "hayir") << "\n";

    yazdir(img, 20);
    Mat buyuk;
    resize(img, buyuk, Size(), 10, 10);
    yazdir(buyuk, 5);
    return 0;
}
