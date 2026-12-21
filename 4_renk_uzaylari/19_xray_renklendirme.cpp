#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

Vec3b renkBul(int gri) {
    int yerler[5] = {0, 70, 130, 200, 255};
    Vec3b renkler[5] = {Vec3b(60, 0, 0), Vec3b(220, 90, 0), Vec3b(60, 180, 40), Vec3b(40, 150, 255), Vec3b(255, 255, 255)};
    int i = 0;
    while (i < 3 && gri > yerler[i + 1]) i++;
    double oran = (double)(gri - yerler[i]) / (yerler[i + 1] - yerler[i]);
    Vec3b sonuc;
    for (int k = 0; k < 3; k++) sonuc[k] = round((1 - oran) * renkler[i][k] + oran * renkler[i + 1][k]);
    return sonuc;
}

int main() {
    vector<String> dosyalar;
    glob("xray/*", dosyalar);
    if (dosyalar.empty()) {
        cout << "xray klasorunde resim yok\n";
        return 1;
    }

    int no = 1;
    for (String dosya : dosyalar) {
        Mat img = imread(dosya, IMREAD_COLOR);
        if (img.empty()) continue;

        Mat gri, griUc;
        cvtColor(img, gri, COLOR_BGR2GRAY);
        cvtColor(gri, griUc, COLOR_GRAY2BGR);

        Mat renkli(img.size(), CV_8UC3);
        for (int y = 0; y < img.rows; y++)
            for (int x = 0; x < img.cols; x++)
                renkli.at<Vec3b>(y, x) = renkBul(gri.at<uchar>(y, x));

        double fark = norm(img, renkli, NORM_L1) / (img.total() * 3);
        cout << no << ". " << dosya << " orijinalle ortalama fark: " << fark << "\n";

        vector<Mat> hepsi = {img, griUc, renkli};
        Mat yanYana;
        hconcat(hepsi, yanYana);
        imwrite("cikti_xray_" + to_string(no) + ".png", yanYana);
        no++;
    }
    return 0;
}
