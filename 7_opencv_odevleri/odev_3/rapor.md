# Ödev 3 - Öznitelik Çıkarma

Bütün sorularda `goruntu.png` resmini kullandım (OpenCV'nin örnek bina resmi, 651x450'ye küçülttüm).

## Soru 5: 8 seleli histogram

Kod: `soru5_histogram_sele.cpp`

0-255 arası parlaklığı 8 seleye böldüm, her sele 32 değer içeriyor. Her pikselin nxn komşuluğunda en çok hangi sele varsa o selenin numarasını (0-7) yazdım, kaydederken 32 ile çarptım.

- Resimde sadece 8 farklı gri ton kaldı (0, 32, 64, ... 224).
- **3x3** (`cikti_sele_3.png`): ayrıntılar duruyor, biraz gürültü var.
- **7x7** (`cikti_sele_7.png`): küçük noktalar gitti, bölgeler daha düzgün.
- **15x15** (`cikti_sele_15.png`): resim yağlı boya gibi oldu, ince çizgiler kayboldu.

Ortalama filtresi gibi yumuşatıyor ama kenarları bulanıklaştırmıyor, çünkü ortalama almak yerine en çok olanı seçiyor.

## Soru 6: LBP

Kod: `soru6_lbp.cpp`

Her pikseli 8 komşusuyla karşılaştırdım. Komşu büyük veya eşitse 1, küçükse 0 yazdım. 8 bit yan yana gelince 0-255 arası bir sayı oluyor.

- `cikti_lbp.png` resminde pencere kenarları ve çimen dokusu belli oluyor.
- En çok görülen kod 255 çıktı. Bütün komşular merkeze eşit veya büyükse 255 oluyor, gökyüzü gibi düz yerlerde bu çok görülüyor.
- Öznitelik olarak LBP kodlarının histogramı kullanılıyor (`cikti_lbp_histogram.png`).
- Taşma olmasın diye resmin parlaklığını önce yarıya indirdim, sonra her piksele 60 ekledim. Ekleme öncesi ve sonrası LBP aynı çıktı (farklı piksel sayısı 0). Çünkü komşular arasındaki büyük-küçük ilişkisi aynı kalıyor.

## Soru 7: HOG

Kod: `soru7_hog.cpp`

Kullandığım OpenCV 5 sürümünde HOG fonksiyonu olmadığı için kendim yazdım:

1. Her pikselde gradyanın büyüklüğünü ve yönünü buldum.
2. Resmi 8x8 piksellik hücrelere böldüm (81x56 hücre), her hücrede 9 yönlü histogram çıkardım.
3. 2x2 hücrelik blokları normalleştirip yan yana ekledim. Vektör uzunluğu 80 x 55 x 36 = 158400.

`cikti_hog.png` resminde her hücredeki kenar yönleri çizgilerle görünüyor. Parlak çizgi güçlü kenar demek. Binanın kat çizgileri ve pencereleri seçiliyor, gökyüzü boş kalıyor.

## Soru 8: SIFT

Kod: `soru8_sift.cpp`

En güçlü 500 noktayı aldım. Her noktanın 128 sayılık bir vektörü var. `cikti_sift.png` resminde dairenin büyüklüğü noktanın ölçeğini, içindeki çizgi yönünü gösteriyor. Noktalar köşelerde ve ağaç dallarında toplandı, düz duvarda ve gökyüzünde neredeyse hiç yok.

## Soru 9: ORB

Kod: `soru9_orb.cpp`

Yine 500 nokta aldım. Her noktanın vektörü 32 byte, yani 256 bit. `cikti_orb.png` resminde noktalar SIFT'e göre daha çok üst üste geldi, resme daha az dağıldı.

### SIFT ve ORB karşılaştırması

Resmi 30 derece döndürüp 0.8 kat küçülttüm ve noktaları eşleştirdim. Eşleşen nokta olması gereken yere 3 pikselden yakınsa doğru saydım.

| | Eşleşme | Doğru | Doğruluk |
|---|---|---|---|
| SIFT | 327 | 306 | %93.6 |
| ORB | 232 | 181 | %78.0 |

Bu resimde SIFT daha başarılı oldu.

## Soru 10: Özniteliklerin karşılaştırması

| Öznitelik | Ne yapar? | Avantaj | Dezavantaj |
|---|---|---|---|
| FAST | Köşe bulur | Çok hızlı, gerçek zamanlı işlere uygun | Sadece nokta bulur, vektör vermez. Ölçek ve yön bilgisi yok, gürültüden etkilenir |
| BRIEF | Noktayı bitlerle tanımlar | Az yer kaplar, Hamming uzaklığı ile çok hızlı karşılaştırılır | Nokta bulmaz. Döndürmeye ve ölçek değişimine dayanıksız |
| ORB | FAST + BRIEF, yön eklenmiş | Hızlı, ücretsiz, döndürmeye dayanıklı | Büyük ölçek değişiminde SIFT kadar iyi değil |
| HOG | Kenar yönlerinin histogramı | Şekli iyi anlatır, ışık değişimine dayanıklı. Yaya tespitinde çok kullanılmış | Döndürmeye dayanıksız, vektörü uzun |
| SIFT | Nokta bulur ve 128 sayıyla tanımlar | Ölçek, döndürme ve ışık değişimine dayanıklı, eşleştirmede güvenilir | Yavaş, vektörü ORB'den büyük (128 float = 512 byte, ORB 32 byte) |
| LBP | Komşularla karşılaştırma | Çok basit ve hızlı, parlaklık değişiminden etkilenmez. Doku ve yüz tanımada iyi | Gürültüye duyarlı, düz bölgelerde kararsız. Temel hali döndürmeye dayanıksız |
| Renk histogramı | Renklerin sayımı | Çok basit, döndürme ve boyuttan az etkilenir | Rengin nerede olduğunu bilmez, ışık değişince bozulur. Aynı renkli farklı cisimleri ayıramaz |

### Hangisi ne zaman?

- **Hız önemliyse (telefon, robot):** ORB
- **Doğruluk önemliyse (panorama, 3 boyutlu model):** SIFT
- **İnsan veya araç gibi belli şekiller:** HOG
- **Doku ve yüz:** LBP
- **Renge göre arama:** Renk histogramı
