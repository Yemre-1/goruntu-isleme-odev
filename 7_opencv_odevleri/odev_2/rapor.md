# Ödev 2 - Stereo Eşleştirme

Middlebury sitesindeki Tsukuba veri setinin 1. ve 3. resimlerini kullandım (`scene1.row3.col1.ppm` sol, `scene1.row3.col3.ppm` sağ). Ortak fonksiyonlar `stereo_ortak.h` dosyasında.

## Hatayı nasıl ölçtüm?

Veri setinde doğru fark haritası da var (`truedisp.row3.col3.pgm`). Bu harita 3. resme göre ve yan yana iki resim için hazırlanmış. Biz 1. ve 3. resmi kullandığımız için aradaki mesafe 2 katı, kayma da 2 katı oluyor. Haritayı buna göre 1. resme taşıdım (`cikti_dogru_harita.png`). Sonuç doğru değerden 2 pikselden fazla sapıyorsa hatalı saydım.

## Soru 1: StereoBM ve StereoSGBM

Kod: `soru1_opencv_stereo.cpp`

| Yöntem | Bulunan piksel | Bulunanlarda hatalı | Süre (ms) |
|---|---|---|---|
| StereoBM | %86.4 | %4.9 | 11 |
| StereoSGBM | %97.6 | %3.4 | 30 |

StereoBM daha hızlı ama emin olamadığı yerleri boş bırakıyor. StereoSGBM daha dolu ve daha az hatalı bir harita veriyor.

### Renklerin anlamı

Renk, bir noktanın iki resim arasında kaç piksel kaydığını gösteriyor. Yakındaki cisimler çok, uzaktakiler az kayar.

- **Kırmızı:** en yakın (lamba)
- **Turuncu, sarı:** heykel ve önündeki kutu
- **Yeşil:** masa
- **Mavi:** en uzak (arkadaki raflar)
- **Siyah:** eşleşme bulunamayan yer. Çoğu cisimlerin kenarında, çünkü orası bir kameradan görünüp diğerinden görünmüyor

### Gerçek derinlik ölçümü sağlıyor mu?

Tek başına hayır. Harita piksel cinsinden kaymayı veriyor, metre vermiyor. Hangi cismin daha yakın olduğunu söyleyebiliriz ama kaç metre uzakta olduğunu söyleyemeyiz. Metreye çevirmek için şu formül lazım:

`Z = f x B / d`

Z uzaklık, f odak uzaklığı (piksel), B iki kamera arasındaki mesafe, d kayma. f ve B kamera kalibrasyonu ile bulunur. Ayrıca uzaklık kaymayla ters orantılı olduğu için uzaktaki cisimlerde 1 piksellik hata çok daha büyük uzaklık hatası yapar.

## Soru 2: Kendi blok eşleştirme kodum

Kod: `soru2_blok_eslestirme.cpp`

Sol resimdeki her blok için sağ resimde aynı satırda 0-31 piksel kaydırarak en benzer bloğu aradım. Benzerlik için piksel farklarının mutlak değer toplamını kullandım.

| Blok | Hatalı | Süre (ms) |
|---|---|---|
| 5x5 | %15.6 | 329 |
| 9x9 | %10.9 | 963 |
| 15x15 | %9.3 | 2513 |

- Küçük blokta ayrıntı daha iyi ama gürültü çok.
- Büyük blokta gürültü azalıyor ama cisimlerin kenarları yayılıyor (lambanın kolu kalınlaşıyor).
- Benim kodum her piksele bir değer veriyor, StereoBM ise emin olmadığını atıyor. Hata oranımın yüksek olmasının bir sebebi bu.
- StereoBM çok daha hızlı, çünkü optimize edilmiş. Ben her blokta bütün toplamı baştan hesaplıyorum.

## Soru 3: SAD, SSD ve ZNCC

Kod: `soru3_sad_ssd_zncc.cpp`

Üç fonksiyonun da parametreleri aynı, blok eşleştirme fonksiyonuna fonksiyon pointer ile gönderdim. Blok 9x9. İkinci denemede kameraların ışığı farklıymış gibi sağ resmi parlattım (1.1 ile çarpıp 15 ekledim).

| Yöntem | Normal hatalı | Sağ resim parlakken hatalı | Süre (ms) |
|---|---|---|---|
| SAD | %10.9 | %66.1 | 1071 |
| SSD | %12.2 | %58.7 | 950 |
| ZNCC | %12.6 | %13.8 | 2222 |

| Yöntem | Avantaj | Dezavantaj |
|---|---|---|
| SAD (farkların mutlak toplamı) | En basit, sadece toplama ve çıkarma var. Tek bir bozuk pikselden az etkileniyor | Parlaklık farkında bozuluyor |
| SSD (farkların kare toplamı) | Basit, büyük farkları daha çok cezalandırıyor | Kare aldığı için gürültülü pikselden çok etkileniyor, parlaklık farkında bozuluyor |
| ZNCC (ortalaması çıkarılmış, normalize edilmiş korelasyon) | Parlaklık ve kontrast farkından çok az etkileniyor | Hesabı uzun, benim kodumda 2 kat yavaş. Düz yüzeylerde güvenilir değil |

İki resmin ışığı aynıysa SAD yeterli ve en iyi sonucu o verdi. Işık farklıysa ZNCC kullanmak gerekiyor.

SSD'nin süresi SAD'a çok yakın çıktı, bu küçük fark derleyiciden kaynaklanıyor olabilir.

## Soru 4: Kendi SGBM kodum

Kod: `soru4_sgbm.cpp` (soruda SGBC yazıyor, OpenCV'deki SGBM algoritması olarak aldım)

Adımlar:

1. Her piksel ve her kayma için 3x3 blokta SAD maliyeti hesaplanıyor.
2. Bu maliyetler 8 yönde (sağ, sol, yukarı, aşağı ve çaprazlar) biriktiriliyor. Komşu pikselin kayması farklıysa ceza ekleniyor.
3. 8 yönün toplamı en küçük olan kayma seçiliyor.

### Smoothness (yumuşaklık) parametresi ne işe yarıyor?

Komşu piksellerin genelde aynı cisme ait olduğunu, yani kaymalarının yakın olması gerektiğini algoritmaya söylüyor.

- **P1:** komşuyla kayma farkı 1 ise eklenen küçük ceza. Eğimli yüzeylere izin veriyor.
- **P2:** fark 1'den büyükse eklenen büyük ceza. Gereksiz sıçramaları engelliyor ama cisim kenarında sıçrama hâlâ mümkün.

| P1 | P2 | Hatalı | Görünüm |
|---|---|---|---|
| 0 | 0 | %24.4 | Ceza yok, harita çok gürültülü |
| 20 | 80 | %5.8 | Gürültünün çoğu gitti |
| 72 | 288 | %3.5 | En iyi sonuç |
| 1000 | 4000 | %8.6 | Fazla yumuşak, lambanın kolu ve kameranın ayağı kayboldu |

Yani ceza çok küçükse gürültü kalıyor, çok büyükse ince cisimler siliniyor. En iyi sonucum (%3.5) OpenCV'nin StereoSGBM sonucuna (%3.4) yakın. Ama OpenCV emin olmadığı pikselleri attığı için bu tam eşit bir karşılaştırma değil. Süre bende yaklaşık 330 ms, OpenCV'de 30 ms.
