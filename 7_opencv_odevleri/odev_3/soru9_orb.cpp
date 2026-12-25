#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    system("chcp 65001 > nul");
    Mat img = imread("goruntu.png", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadı\n";
        return 1;
    }
    Mat gri;
    cvtColor(img, gri, COLOR_BGR2GRAY);

    vector<KeyPoint> noktalar;
    Mat tanimlayici; // her satır bir noktanın öznitelik vektörü
    ORB::create(500)->detectAndCompute(gri, noArray(), noktalar, tanimlayici);
    cout << "Bulunan nokta: " << noktalar.size() << "\n";
    cout << "Her noktanın vektörü: " << tanimlayici.cols << " byte (her byte 8 bit)\n";

    // daire büyüklüğü noktanın bulunduğu ölçeği, içindeki çizgi yönünü gösteriyor
    Mat sonuc;
    drawKeypoints(img, noktalar, sonuc, Scalar::all(-1), DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
    imwrite("cikti_orb.png", sonuc);

    // resmi 30 derece döndürüp kaç noktanın doğru eşleştiğine baktım
    Mat M = getRotationMatrix2D(Point2f(gri.cols / 2, gri.rows / 2), 30, 0.8);
    Mat donmus;
    warpAffine(gri, donmus, M, gri.size());
    vector<KeyPoint> noktalar2;
    Mat tanimlayici2;
    ORB::create(500)->detectAndCompute(donmus, noArray(), noktalar2, tanimlayici2);

    vector<DMatch> eslesme;
    BFMatcher(NORM_HAMMING, true).match(tanimlayici, tanimlayici2, eslesme);
    int dogru = 0;
    for (DMatch& e : eslesme) {
        Point2f p = noktalar[e.queryIdx].pt, q = noktalar2[e.trainIdx].pt;
        double x = M.at<double>(0, 0) * p.x + M.at<double>(0, 1) * p.y + M.at<double>(0, 2);
        double y = M.at<double>(1, 0) * p.x + M.at<double>(1, 1) * p.y + M.at<double>(1, 2);
        if (hypot(x - q.x, y - q.y) < 3) dogru++;
    }
    cout << "Döndürülmüş resimle eşleşme: " << eslesme.size() << ", doğru olan: " << dogru << "\n";
    return 0;
}
