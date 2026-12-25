# Ödev 1 - Renk Uzayları ve BMP İşlemleri

Kodları C++ ve OpenCV ile yazdım. `renkli.bmp` ve `insan.bmp` resimlerini OpenCV'nin örnek resimlerinden hazırladım.

## Soru 1: Renk uzayları

Renk uzayı, bir rengin sayılarla nasıl ifade edildiğini belirler. Aynı renk farklı uzaylarda farklı sayılarla yazılır.

| Renk uzayı | Kanallar | Avantajı | Dezavantajı |
|---|---|---|---|
| RGB | Kırmızı, yeşil, mavi | Basit, ekran ve kameralar bunu kullanıyor, dönüşüm gerekmiyor | Parlaklık ve renk birbirine karışık, ışık değişince üç kanal da değişiyor |
| Gri | Sadece parlaklık | Tek kanal, az yer kaplıyor ve hızlı işleniyor | Renk bilgisi kayboluyor, farklı renkler aynı gri tona düşebiliyor |
| HSV | Renk tonu, doygunluk, parlaklık | Renk tek kanalda (H), renge göre seçim yapmak kolay | Gri ve çok koyu piksellerde H güvenilir değil, kırmızı H'nin hem başında hem sonunda |
| HSI | Renk tonu, doygunluk, yoğunluk | Rengi parlaklıktan ayırıyor, I üç kanalın ortalaması | Hesabı daha yavaş (arccos var), OpenCV'de hazır fonksiyonu yok |
| YUV / YCbCr | Parlaklık ve iki renk farkı | Parlaklık ayrı, renk kanalları küçültülerek sıkıştırma yapılabiliyor | Renk kanallarını insanın yorumlaması zor |
| CIE Lab | Açıklık, yeşil-kırmızı, mavi-sarı | İki renk arasındaki uzaklık gözün gördüğü farka yakın | Dönüşümü daha karmaşık, beyaz noktaya (ışık kaynağına) bağlı |

### Hangi problemde hangisi?

- **Ekranda gösterme, kaydetme:** RGB
- **Kenar bulma, eşikleme, yazı okuma:** Gri, çünkü bu işlerde genelde renge gerek yok
- **Belli renkteki nesneyi bulma (trafik levhası, renkli top):** HSV veya HSI
- **Video ve JPEG sıkıştırma:** YUV / YCbCr. Göz parlaklığa renkten daha duyarlı olduğu için renk kanalları daha az veriyle saklanabiliyor
- **Ten tespiti:** YCbCr ve HSV
- **Renk karşılaştırma, baskı ve boya kontrolü:** CIE Lab

Kaynak: [OpenCV renk dönüşümleri](https://docs.opencv.org/4.x/de/d25/imgproc_color_conversions.html)

## Soru 2: Renkli resmi griye çevirme

Kod: `soru2_gri_resim.cpp`

| Resim | Boyut | Kanal | Hesaplanan (byte) | Diskteki (byte) | Fark |
|---|---|---|---|---|---|
| `renkli.bmp` | 1000x1000 | 3 | 3 000 000 | 3 000 054 | 54 |
| `cikti_gri.bmp` | 1000x1000 | 1 | 1 000 000 | 1 001 078 | 1078 |

Hesaplanan değer = genişlik x yükseklik x kanal sayısı (her kanal 1 byte).

BMP sıkıştırma yapmadığı için diskteki boyut hesapla neredeyse aynı. Renkli resimdeki 54 byte dosyanın başlık bilgisi. Gri resimde başlığa ek olarak 256 renklik palet var: 256 x 4 = 1024, 1024 + 54 = 1078.

Renkli resim gri resmin 2.997 katı yer kaplıyor, yani kanal sayısı oranı olan 3'e çok yakın.

## Soru 3: 8K resmi 2'ye bölme

Kod: `soru3_8k_resim.cpp`

7680x4320 boyutunda 3 kanallı bir renk geçişi resmi oluşturdum, sonra her pikselin üç kanalını da 2'ye böldüm. Resim karardı.

Süreyi `chrono::steady_clock` ile ölçtüm. Tek ölçüm yanıltabileceği için 10 kere ölçtüm. Resmi açma, kopyalama ve kaydetme süreye dahil değil.

| | Süre (ms) |
|---|---|
| En kısa | 93.9 |
| En uzun | 105.3 |
| Ortalama | 100.4 |

Yaklaşık 33 milyon piksel, yani 99.5 milyon değer 0.1 saniyede bölündü. Ölçümler bilgisayarın o anki yoğunluğuna göre biraz değişiyor. Kodu `-O2` ile derledim.

8K resimlerin her biri yaklaşık 95 MB olduğu için git'e eklemedim. Program çalışınca `resim_8k.bmp` ve `cikti_8k_yarim.bmp` olarak yeniden oluşuyor.

## Soru 4: Renk uzayı dönüşümleri

Kod: `soru4_renk_donusum.cpp`

`renkli.bmp` resmini HSV, HSI, YUV ve Lab'a çevirip `cikti_hsv.bmp`, `cikti_hsi.bmp`, `cikti_yuv.bmp` ve `cikti_lab.bmp` olarak kaydettim. HSV, YUV ve Lab için `cvtColor` kullandım. HSI OpenCV'de olmadığı için formülünü kendim yazdım.

Kaydedilen resimlerin renkleri garip görünüyor. Bunun sebebi, resim programının H, S, V gibi kanalları mavi, yeşil, kırmızı sanıp göstermesi. Aslında veri doğru, sadece gösterim farklı.

HSV ve HSI resimleri birbirine benziyor çünkü ikisinde de ilk kanal renk tonu. Parlaklık kanalı farklı: HSV en büyük kanalı alıyor, HSI üç kanalın ortalamasını alıyor.

## Soru 5: Ten tespiti

Kod: `soru5_ten_tespiti.cpp`

Ten olmayan pikselleri tam kırmızı (R=255, G=0, B=0) yaptım. Kullandığım sınırlar:

| Renk uzayı | Koşul | Ten çıkan alan |
|---|---|---|
| RGB | R > 95, G > 40, B > 20, en büyük - en küçük > 15, R - G > 15, R > B | %44.2 |
| YCbCr | 133 ≤ Cr ≤ 173, 77 ≤ Cb ≤ 127 | %47.7 |
| HSV | H ≤ 25 veya H ≥ 170, 40 ≤ S ≤ 180, V ≥ 60 | %42.5 |

### Sonuçlar

- Üçü de yüzü ve boynu buldu, arka planı ve tişörtü attı.
- RGB'de kaşlar, burun altı ve gözler kırmızı oldu. Bu resimde ışık düzgün olduğu için RGB de iyi çalıştı. Koşullar doğrudan parlaklığa bağlı olduğu için karanlık bir resimde daha kötü olmasını beklerim.
- YCbCr'de sadece iki kanala bakmak yetti. Parlaklığa (Y) bakmadığım için gölgeli yerleri kaçırmadı ama saçın alnın üstündeki kısmını ve kaşları da ten sandı. Dudak ve burnun bir kısmı ise kırmızı oldu.
- HSV'nin sonucu RGB'ye yakın çıktı. V ≥ 60 koşulu saçı eledi ama burun altındaki gölge de gitti.

YCbCr ve HSV'nin asıl avantajı parlaklığı renkten ayırması. Yine de sabit sınırlar her resimde aynı sonucu vermez, ışığa ve ten rengine göre ayarlamak gerekir. Ahşap veya kum gibi tene benzeyen renkler de yanlışlıkla ten çıkabilir.
