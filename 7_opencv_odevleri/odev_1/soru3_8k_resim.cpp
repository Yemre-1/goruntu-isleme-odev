#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>
using namespace std;
using namespace cv;

int main() {
    system("chcp 65001 > nul");

    // 8K resim oluşturma (7680x4320, 3 kanal)
    Mat yeni(4320, 7680, CV_8UC3);
    for (int y = 0; y < yeni.rows; y++) {
        for (int x = 0; x < yeni.cols; x++) {
            uchar b = x * 255 / yeni.cols;
            uchar g = y * 255 / yeni.rows;
            yeni.at<Vec3b>(y, x) = Vec3b(b, g, 200);
        }
    }
    imwrite("resim_8k.bmp", yeni);

    Mat img = imread("resim_8k.bmp", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }
    cout << "Boyut: " << img.cols << "x" << img.rows << ", " << img.channels() << " kanal\n";

    // Tek ölçüm yanıltabilir, o yüzden 10 kere ölçüp ortalamasını aldım.
    // Süreye sadece bölme işlemi dahil, açma ve kaydetme dahil değil.
    Mat sonuc;
    double toplam = 0;
    for (int i = 1; i <= 10; i++) {
        sonuc = img.clone();

        auto baslangic = chrono::steady_clock::now();
        for (int y = 0; y < sonuc.rows; y++) {
            for (int x = 0; x < sonuc.cols; x++) {
                Vec3b& p = sonuc.at<Vec3b>(y, x);
                p[0] = p[0] / 2;
                p[1] = p[1] / 2;
                p[2] = p[2] / 2;
            }
        }
        auto bitis = chrono::steady_clock::now();

        double ms = chrono::duration<double, milli>(bitis - baslangic).count();
        cout << i << ". ölçüm: " << ms << " ms\n";
        toplam += ms;
    }
    cout << "Ortalama süre: " << toplam / 10 << " ms\n";

    imwrite("cikti_8k_yarim.bmp", sonuc);
    return 0;
}
