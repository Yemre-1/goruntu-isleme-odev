#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>
using namespace std;
using namespace cv;

int main() {
    system("chcp 65001 > nul"); // konsolda Türkçe karakterler düzgün çıksın diye

    Mat img = imread("renkli.bmp", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    Mat gri;
    cvtColor(img, gri, COLOR_BGR2GRAY);
    imwrite("cikti_gri.bmp", gri);

    // genişlik * yükseklik * kanal sayısı = piksellerin kapladığı byte
    long long renkliHesap = (long long)img.cols * img.rows * img.channels();
    long long griHesap = (long long)gri.cols * gri.rows * gri.channels();
    long long renkliDisk = filesystem::file_size("renkli.bmp");
    long long griDisk = filesystem::file_size("cikti_gri.bmp");

    cout << "Renkli resim: " << img.cols << "x" << img.rows << ", " << img.channels() << " kanal\n";
    cout << "  Hesaplanan: " << renkliHesap << " byte\n";
    cout << "  Diskteki:   " << renkliDisk << " byte (fark " << renkliDisk - renkliHesap << ")\n";
    cout << "Gri resim: " << gri.cols << "x" << gri.rows << ", " << gri.channels() << " kanal\n";
    cout << "  Hesaplanan: " << griHesap << " byte\n";
    cout << "  Diskteki:   " << griDisk << " byte (fark " << griDisk - griHesap << ")\n";
    cout << "Renkli / gri oranı: " << (double)renkliDisk / griDisk << "\n";

    imshow("Renkli Resim", img);
    imshow("Gri Resim", gri);
    waitKey(0);
    return 0;
}
