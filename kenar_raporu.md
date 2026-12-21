# Kenar Tespit Yöntemlerinin Karşılaştırması

Prewitt, Sobel, Laplacian, 7x7 LoG ve Canny yöntemlerini doğruluk ve süre açısından karşılaştırdım.

## Doğruluğu nasıl ölçtüm?

Zar resminde gerçek kenarların nerede olduğu bilinmiyor. Bu yüzden içinde dikdörtgen, daire ve üçgen olan bir test resmi oluşturup gürültü ekledim (`test_sekiller.png`). Gerçek kenarlar `test_gercek_kenar.png` dosyasında. Her yöntem için birçok eşik denedim ve en iyi F1 değerini aldım. 1 piksellik kaymaları doğru saydım.

| Yöntem | Gauss yok | 5x5 Gauss var |
|---|---|---|
| Prewitt | 0.996 | 0.969 |
| Sobel | 0.997 | 0.970 |
| Laplacian | 0.533 | 0.850 |
| LoG 7x7 | 0.865 | 0.898 |
| Canny | 1.000 | 1.000 |

## Süre

515x388 resimde 200 tekrarın ortalaması. Süreye 5x5 Gauss da dahil.

| Yöntem | Süre (ms) |
|---|---|
| Canny | 0.48 |
| Sobel | 1.75 |
| Prewitt | 1.78 |
| Laplacian | 1.81 |
| LoG 7x7 | 4.02 |

Canny daha çok adımdan oluşmasına rağmen en hızlısı çıktı. Çünkü OpenCV'nin hazır Canny fonksiyonu çok optimize edilmiş. Diğerlerinde `filter2D` ve kendi döngülerimi kullandım. Yani bu tablo yöntemlerin kendisini değil, bu kodların hızını gösteriyor. LoG'un yavaş olması normal, 7x7 filtrede her piksel için 49 çarpma var.

## Laplacian, Sobel ve Prewitt

- Sobel ve Prewitt birinci türeve bakıyor, kenarda büyük değer veriyor. Laplacian ikinci türeve bakıyor, kenarda işaret değiştiriyor. O yüzden Laplacian'da kenarı sıfır geçişinden buldum.
- Laplacian tek filtreyle bütün yönlere bakıyor ama kenarın yönünü vermiyor.
- Laplacian gürültüden çok etkileniyor. Gauss kullanmayınca F1 0.533'te kaldı, Gauss ile 0.850'ye çıktı.
- Laplacian'ın kenarları ince ama kopuk. Sobel ve Prewitt'in kenarları kalın ama daha bütün.

## 7x7 LoG

LoG, Gauss ile Laplacian'ın tek filtrede birleşmiş hali (sigma = 1). Yumuşatmayı kendi içinde yaptığı için Gauss olmadan bile Laplacian'dan çok daha iyi (0.865 ve 0.533). Önceden Gauss uygulamak LoG'a az katkı sağladı (0.898).

Sobel ve Prewitt'te ise 5x5 Gauss sonucu biraz düşürdü. Sebebi bulanıklığın kenarları kalınlaştırması. Test resmindeki gürültü çok fazla olmadığı için yumuşatmaya pek ihtiyaç kalmadı.

Zar resminde bulanık duran arkadaki zarları LoG neredeyse hiç bulamadı, Sobel ve Canny buldu.

## Canny

Test resminde en iyi sonuç Canny'den geldi. Kenarları ince ve kopuksuz. Gerçekte 1597 kenar pikseli var, Canny 1767, Sobel 3488 piksel buldu. Sobel'in fazlası kenarların kalın olmasından geliyor. Canny'de non-maximum suppression kenarı inceltiyor, iki eşikli hysteresis de zayıf ama bağlı kenarları koruyor.

## Kendi yazdığım Canny

`15_canny.cpp` dosyasında dört adım ayrı fonksiyon olarak yazıldı:

1. `gaussFiltre`: 5x5 Gauss ile gürültü bastırma
2. `sobelGradyan`: gradyanın büyüklüğü ve açısı
3. `nonMaximumSuppression`: kenarları inceltme
4. `hysteresisThresholding`: iki eşikle kenarları seçme (50 ve 100)

Aynı yumuşatılmış resimde ve aynı eşiklerde OpenCV ile karşılaştırdım. 199820 pikselin sadece 8 tanesi farklı çıktı (4273 ve 4265 kenar pikseli).

## Sonuç

- En temiz kenarlar için Canny en iyi seçim.
- Basit ve hızlı bir çözüm için Sobel yeterli.
- Laplacian tek başına kullanılmamalı, önce yumuşatma gerekiyor. LoG bu yüzden daha mantıklı.
- Test tek bir resimle ve tek bir gürültü seviyesiyle yapıldı, başka resimlerde sıralama değişebilir.
