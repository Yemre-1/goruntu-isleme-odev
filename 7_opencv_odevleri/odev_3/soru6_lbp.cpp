#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

// 8 komşuyu merkezle karşılaştırır, büyük veya eşitse 1 yazar. 8 bit = 0-255 arası sayı
Mat lbpYap(const Mat& gri) {
    int dy[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int dx[8] = {-1, 0, 1, 1, 1, 0, -1, -1};
    Mat lbp(gri.size(), CV_8UC1, Scalar(0));
    for (int y = 1; y < gri.rows - 1; y++) {
        for (int x = 1; x < gri.cols - 1; x++) {
            int kod = 0;
            for (int k = 0; k < 8; k++)
                if (gri.at<uchar>(y + dy[k], x + dx[k]) >= gri.at<uchar>(y, x))
                    kod += 1 << (7 - k);
            lbp.at<uchar>(y, x) = kod;
        }
    }
    return lbp;
}

int main() {
    system("chcp 65001 > nul");
    Mat gri = imread("goruntu.png", IMREAD_GRAYSCALE);
    if (gri.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }

    Mat lbp = lbpYap(gri);
    imwrite("cikti_lbp.png", lbp);

    // öznitelik olarak LBP resminin histogramı kullanılıyor
    int hist[256] = {0};
    for (int y = 1; y < lbp.rows - 1; y++)
        for (int x = 1; x < lbp.cols - 1; x++)
            hist[lbp.at<uchar>(y, x)]++;
    int enBuyuk = *max_element(hist, hist + 256);

    Mat resim(300, 512, CV_8UC3, Scalar(255, 255, 255));
    for (int i = 0; i < 256; i++) {
        int boy = 280.0 * hist[i] / enBuyuk;
        if (boy > 0) rectangle(resim, Rect(i * 2, 300 - boy, 2, boy), Scalar(150, 0, 0), FILLED);
    }
    imwrite("cikti_lbp_histogram.png", resim);
    cout << "En çok görülen LBP kodu: " << max_element(hist, hist + 256) - hist << "\n";

    // resim parlayınca LBP değişiyor mu diye baktım
    Mat parlak = gri / 2 + 60;
    Mat yarim = gri / 2;
    cout << "Yarım parlaklık ile +60 eklenmiş hali arasında farklı LBP sayısı: "
         << countNonZero(lbpYap(parlak) != lbpYap(yarim)) << "\n";
    return 0;
}
