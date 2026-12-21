#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main() {
    Mat img = imread("xray/pngImg_36.jpg", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Resim okunamadi\n";
        return 1;
    }
    Mat gri, kenar, sadeceMedyan, kalin, temiz;
    cvtColor(img, gri, COLOR_BGR2GRAY);
    GaussianBlur(gri, gri, Size(5, 5), 0);
    Canny(gri, kenar, 100, 200);

    medianBlur(kenar, sadeceMedyan, 3);
    dilate(kenar, kalin, Mat::ones(3, 3, CV_8U));
    medianBlur(kalin, temiz, 3);
    cout << "Canny kenar pikseli: " << countNonZero(kenar) << "\n";
    cout << "Dogrudan medyan sonrasi: " << countNonZero(sadeceMedyan) << "\n";
    cout << "Kalinlastirma ve medyan sonrasi: " << countNonZero(temiz) << "\n";
    imwrite("cikti_hough_kenar.png", temiz);

    vector<Vec2f> dogrular;
    HoughLines(temiz, dogrular, 1, CV_PI / 180, 420);
    Mat sonuc1 = img.clone();
    for (Vec2f d : dogrular) {
        double c = cos(d[1]), s = sin(d[1]);
        Point p1(cvRound(d[0] * c - 2000 * s), cvRound(d[0] * s + 2000 * c));
        Point p2(cvRound(d[0] * c + 2000 * s), cvRound(d[0] * s - 2000 * c));
        line(sonuc1, p1, p2, Scalar(0, 0, 255), 1);
    }
    cout << "HoughLines: " << dogrular.size() << " dogru\n";
    imwrite("cikti_hough_lines.png", sonuc1);

    vector<Vec4i> parcalar;
    HoughLinesP(temiz, parcalar, 1, CV_PI / 180, 100, 100, 5);
    Mat sonuc2 = img.clone();
    for (Vec4i p : parcalar) line(sonuc2, Point(p[0], p[1]), Point(p[2], p[3]), Scalar(0, 0, 255), 2);
    cout << "HoughLinesP: " << parcalar.size() << " dogru parcasi\n";
    imwrite("cikti_hough_linesp.png", sonuc2);
    return 0;
}
