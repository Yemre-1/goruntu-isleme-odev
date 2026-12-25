#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

// OpenCV'de hazır HSI dönüşümü olmadığı için formülle yazdım
Mat hsiYap(const Mat& img) {
    Mat hsi(img.size(), CV_8UC3);
    for (int y = 0; y < img.rows; y++) {
        for (int x = 0; x < img.cols; x++) {
            Vec3b p = img.at<Vec3b>(y, x);
            double b = p[0] / 255.0;
            double g = p[1] / 255.0;
            double r = p[2] / 255.0;

            double I = (r + g + b) / 3;

            double S = 0;
            if (I > 0) S = 1 - min(r, min(g, b)) / I;

            double H = 0;
            double pay = ((r - g) + (r - b)) / 2;
            double payda = sqrt((r - g) * (r - g) + (r - b) * (g - b));
            if (payda > 0) {
                double oran = max(-1.0, min(1.0, pay / payda));
                H = acos(oran) * 180 / CV_PI;
                if (b > g) H = 360 - H;
            }

            // H 0-360 arası, 1 byte'a sığsın diye 2'ye böldüm (OpenCV de HSV'de böyle yapıyor)
            hsi.at<Vec3b>(y, x) = Vec3b(cvRound(H / 2) % 180, cvRound(S * 255), cvRound(I * 255));
        }
    }
    return hsi;
}

int main() {
    system("chcp 65001 > nul");

    Mat img = imread("renkli.bmp", IMREAD_COLOR); // OpenCV resmi BGR sırasıyla okuyor
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    Mat hsv, yuv, lab;
    cvtColor(img, hsv, COLOR_BGR2HSV);
    cvtColor(img, yuv, COLOR_BGR2YUV);
    cvtColor(img, lab, COLOR_BGR2Lab);
    Mat hsi = hsiYap(img);

    imwrite("cikti_hsv.bmp", hsv);
    imwrite("cikti_hsi.bmp", hsi);
    imwrite("cikti_yuv.bmp", yuv);
    imwrite("cikti_lab.bmp", lab);
    cout << "HSV, HSI, YUV ve Lab resimleri kaydedildi\n";
    return 0;
}
