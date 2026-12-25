#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

const int HUCRE = 8;  // hücre 8x8 piksel
const int SELE = 9;   // 0-180 derece, her sele 20 derece

int main() {
    system("chcp 65001 > nul");
    Mat gri = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (gri.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    int satir = gri.rows / HUCRE, sutun = gri.cols / HUCRE;
    vector<vector<vector<float>>> hist(satir, vector<vector<float>>(sutun, vector<float>(SELE, 0)));

    // 1. adım: her hücre için gradyan yönü histogramı
    for (int y = 1; y < satir * HUCRE - 1; y++) {
        for (int x = 1; x < sutun * HUCRE - 1; x++) {
            float gx = gri.at<uchar>(y, x + 1) - gri.at<uchar>(y, x - 1);
            float gy = gri.at<uchar>(y + 1, x) - gri.at<uchar>(y - 1, x);
            float buyukluk = sqrt(gx * gx + gy * gy);
            float aci = atan2(gy, gx) * 180 / CV_PI;
            if (aci < 0) aci += 180;
            if (aci >= 180) aci -= 180;

            // değeri açıya en yakın iki seleye paylaştırıyorum
            float yer = aci / 20 - 0.5f;
            int s1 = floor(yer);
            float oran = yer - s1;
            hist[y / HUCRE][x / HUCRE][(s1 + SELE) % SELE] += buyukluk * (1 - oran);
            hist[y / HUCRE][x / HUCRE][(s1 + 1) % SELE] += buyukluk * oran;
        }
    }

    // 2. adım: 2x2 hücrelik bloklarda normalleştirme, hepsi yan yana gelince öznitelik vektörü
    vector<float> oznitelik;
    for (int by = 0; by + 1 < satir; by++) {
        for (int bx = 0; bx + 1 < sutun; bx++) {
            vector<float> blok;
            for (int j = 0; j < 2; j++)
                for (int i = 0; i < 2; i++)
                    for (float v : hist[by + j][bx + i]) blok.push_back(v);
            float kareToplam = 0;
            for (float v : blok) kareToplam += v * v;
            for (float v : blok) oznitelik.push_back(v / sqrt(kareToplam + 1));
        }
    }
    cout << "Hücre sayısı: " << sutun << "x" << satir << "\n";
    cout << "Öznitelik vektörü uzunluğu: " << oznitelik.size() << "\n";

    // 3. adım: her hücreye kenar yönlerini çizme (daha rahat görünsün diye 2 kat büyük)
    float enBuyuk = 0;
    for (auto& s : hist)
        for (auto& h : s)
            for (float v : h) enBuyuk = max(enBuyuk, v);

    int b = HUCRE * 2;
    Mat resim(satir * b, sutun * b, CV_8UC1, Scalar(0));
    for (int y = 0; y < satir; y++) {
        for (int x = 0; x < sutun; x++) {
            for (int k = 0; k < SELE; k++) {
                // kenar, gradyana dik olduğu için 90 derece ekledim
                double aci = (k * 20 + 10 + 90) * CV_PI / 180;
                Point2f yon(cos(aci) * b / 2, sin(aci) * b / 2);
                int parlaklik = 255 * sqrt(hist[y][x][k] / enBuyuk); // zayıf kenarlar da görünsün diye karekök
                Mat cizgi = resim(Rect(x * b, y * b, b, b));
                Mat gecici(b, b, CV_8UC1, Scalar(0));
                Point2f orta(b / 2, b / 2);
                line(gecici, orta - yon, orta + yon, Scalar(parlaklik));
                max(cizgi, gecici, cizgi);
            }
        }
    }
    imwrite("cikti_hog.png", resim);
    return 0;
}
