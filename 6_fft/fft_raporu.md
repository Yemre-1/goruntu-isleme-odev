# FFT Görevi Raporu

DFT hazır fonksiyon kullanılmadan yazıldı. OpenCV `dft` ile en büyük fark 0.00000001'den küçük.

## 3. Gürültülü sinyalde Gauss ve medyan

Grafik: `cikti_sinyal_filtre.png`

| Sinyal | Temiz sinyale göre hata (RMSE) |
|---|---|
| Gürültülü | 2.35 |
| Gauss | 1.21 |
| Medyan | 1.54 |
| Önce Gauss sonra medyan | 1.08 |

Gauss daha iyi sonuç verdi. Çünkü eklenen gürültü her elemana yayılmış, ortalama alınca artı ve eksi değerler birbirini götürüyor. Medyan daha çok tek tük büyük sıçramalarda işe yarıyor. Medyan sonucunda düz basamaklar görülüyor.

## 4 ve 5. Harmonik vektörler

Grafikler: `cikti_fft_50hz.png`, `cikti_fft_30hz.png`, `cikti_fft_toplam.png`

| Gürültülü sinyal | 30. harmonik | 50. harmonik | Diğerlerinin en büyüğü |
|---|---|---|---|
| 50 Hz, genlik 12 | 0.27 | 12.00 | 0.53 |
| 30 Hz, genlik 5 | 4.99 | 0.13 | 0.21 |
| Toplam | 5.18 | 12.11 | 0.53 |

- Temiz sinyalde sadece kendi frekansında bir çubuk var, yüksekliği genliğe eşit.
- Gürültü tek bir frekansta toplanmıyor, bütün harmoniklere az az dağılıyor. Bu yüzden asıl frekanslar gürültüye rağmen rahatça görülüyor.
- İki sinyal toplanınca harmonikleri de toplanıyor. Zaman grafiğine bakınca ayırmak zor, harmonik vektörde iki ayrı çubuk var.

## 6. Frekans filtresi

Genliği 2'nin altında kalan harmonikler sıfırlanıp ters DFT alındı.

| Sinyal | Önceki hata | Sonraki hata |
|---|---|---|
| 50 Hz | 3.41 | 0.18 |
| 30 Hz | 1.45 | 0.07 |
| Toplam | 3.70 | 0.21 |

Gürültünün çoğu gitti. Eşik en küçük gerçek harmonikten (5) küçük, gürültü harmoniklerinden (0.53) büyük olmalı. Bu örnekte 1 ile 4 arası bir değer uygun.

## 8. Gürültünün harmonik matrise etkisi

Resim: `cikti_fft_harmonik.png` (üstte resimler, altta harmonik matrisler, ortası düşük frekans)

| Resim | Yüksek frekanstaki enerji |
|---|---|
| Orijinal | %0.26 |
| Gauss gürültülü | %9.99 |
| Tuz biber gürültülü | %44.11 |

Orijinal resimde enerji ortada, yani düşük frekanslarda toplanmış. Gürültü eklenince matrisin kenarları da aydınlanıyor. Tuz biberde piksel birden 0 veya 255 olduğu için etki daha büyük.

## 9. Ters DFT ile geri dönme

Resim: `cikti_fft_ters.png` (orijinal, gürültülü, filtrelenmiş)

Orijinal resme DFT ve ters DFT uygulanınca aynı resim geri geliyor (ZNCC 1). Gürültülü resme sadece ters DFT uygulamak gürültüyü silmiyor, gürültülü resim geri geliyor. Bu yüzden eşiğin altındaki harmonikler silindi. En iyi eşik, orijinal resimle karşılaştırılarak seçildi.

| Resim | ZNCC önce | ZNCC sonra |
|---|---|---|
| Gauss gürültülü | 0.937 | 0.985 |
| Tuz biber gürültülü | 0.674 | 0.956 |

Tuz biberde sayı yükselse de resim epey bulanıklaştı. Bu gürültü için medyan filtre daha uygun.

### Yakınlık ölçen metrikler

| Metrik | Avantajı | Dezavantajı |
|---|---|---|
| MAE / SAD | Basit ve hızlı, tek tük büyük hatalardan az etkilenir | Parlaklık değişince büyür |
| MSE / SSD | Basit, büyük hataları öne çıkarır | Tek tük hatalı pikselden çok etkilenir, göze göre değildir |
| PSNR | dB cinsinden, sık kullanılır | MSE'den hesaplandığı için aynı sorunları taşır |
| NCC | Resmin bir sayıyla çarpılmasından etkilenmez | Sabit sayı eklenmesinden etkilenir |
| ZNCC | Hem çarpmadan hem eklemeden etkilenmez, sonuç -1 ile 1 arasında | Hesabı daha uzun, parlaklık hatasını göstermez, düz resimde tanımsız |
| SSIM | Parlaklık, kontrast ve yapıya birlikte bakar, göze daha yakın | Hesabı daha karmaşık, pencere boyutuna bağlı |

Örnek: orijinal resimle `0.75*p + 20` uygulanmış hali karşılaştırılınca ZNCC 0.99999 çıktı, MSE ise 1441. ZNCC'ye göre resimler aynı, MSE'ye göre çok farklı.

## 10. Frekans filtreleri

Resim: `cikti_fft_filtreler.png`. Satırlar: orijinal, Gauss, tuz biber. Sütunlar: filtresiz, low-pass, high-pass, band-pass, band-reject. High-pass ve band-pass sonuçlarına görünmeleri için 128 eklendi.

Tabloda ZNCC orijinal resme göre.

| Filtre | Gauss gürültülü | Tuz biber gürültülü |
|---|---|---|
| Filtresiz | 0.937 | 0.674 |
| Low-pass | 0.992 | 0.969 |
| High-pass | 0.088 | 0.101 |
| Band-pass | 0.305 | 0.152 |
| Band-reject | 0.948 | 0.754 |

| Filtre | Gürültü | Kenarlar | Genel parlaklık |
|---|---|---|---|
| Low-pass | Çoğunu siler | Bulanıklaştırır | Değişmez |
| High-pass | Gürültüyü bırakır, öne çıkarır | İnce kenarlar kalır | Sıfırlanır |
| Band-pass | Bir kısmını siler | Kalın kenarlar belirgin kalır | Sıfırlanır |
| Band-reject | En yüksek frekanslı gürültü kalır | Yumuşar | Değişmez |

- Ortalama parlaklık harmonik matrisin (0,0) elemanında tutuluyor. High-pass ve band-pass bu elemanı sildiği için ortalama 0 oluyor.
- Gürültü ve kenarlar ikisi de yüksek frekansta olduğu için low-pass gürültüyü silerken kenarları da yumuşatıyor.
- Bu resimlerde gürültü temizlemek için en uygunu low-pass oldu.
