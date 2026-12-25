# Ödev 5 - Öznitelik Vektörleri ve Benzerlik

`goruntu.png` (OpenCV'nin örnek meyve resmi) üzerinde 80x80 piksellik 4 bölge (ROI) seçtim: 1 ve 2 portakal, 3 limon, 4 yeşil limon. Bölgeler `cikti_bolgeler.png` resminde görünüyor. Vektörleri çıkaran fonksiyonlar `oznitelikler.h` dosyasında.

## Soru 1: Renk histogramı vektörü

Kod: `soru1_renk_vektoru.cpp`

Her renk kanalını 16 seleye böldüm ve üç histogramı yan yana koydum: 16 + 16 + 16 = 48 sayı. Sonra toplamı 1 olacak şekilde böldüm, böylece bölge büyüklüğü sonucu etkilemiyor.

`cikti_renk_vektorleri.png` resminde yukarıdan aşağıya 4 bölgenin vektörü var. İki portakalın grafiği birbirine benziyor. Limonda mavi daha fazla, yeşil limonda kırmızı daha az.

## Soru 2: Diğer öznitelik vektörleri

Kod: `soru2_diger_vektorler.cpp`, bütün vektörler `cikti_vektorler.csv` dosyasında.

| Öznitelik | Uzunluk | Nasıl vektör oldu? |
|---|---|---|
| Renk | 48 | 3 kanalın histogramı yan yana |
| LBP | 256 | LBP kodlarının histogramı |
| HOG | 1764 | Bölge 64x64 yapıldı, 7 x 7 blok x 36 |
| SIFT | 128 | Bölgedeki noktaların vektörlerinin ortalaması |

Karşılaştırma yapabilmek için vektörlerin uzunluğu her bölgede aynı olmalı. HOG'da bu yüzden bölgeyi sabit boyuta getirdim. SIFT'te her bölgede farklı sayıda nokta çıktığı için ortalama aldım. Ortalama alınca bilgi kaybı oluyor ama en basit yol bu.

## Soru 3: Benzerlik ölçütü

Kod: `soru3_benzerlik.cpp`

Üç ölçüt yazdım:

- **Öklid:** iki vektör arasındaki düz uzaklık. 0 aynı demek.
- **Ki-kare:** farkın karesini toplama bölüyor. 0 aynı demek. Histogramlar için uygun.
- **Kosinüs:** vektörlerin arasındaki açıya bakıyor. 1 aynı yönde demek, uzunluktan etkilenmiyor.

Bütün bölgeleri Portakal 1 ile karşılaştırdım. Kendisiyle karşılaştırınca öklid ve ki-kare 0, kosinüs 1 çıktı, yani fonksiyonlar doğru çalışıyor.

| Öznitelik | Bölge | Öklid | Ki-kare | Kosinüs |
|---|---|---|---|---|
| Renk | **Portakal 2** | **0.237** | **0.240** | **0.684** |
| Renk | Limon | 0.390 | 0.539 | 0.355 |
| Renk | Yeşil limon | 0.423 | 0.636 | 0.249 |
| LBP | Portakal 2 | 0.066 | 0.081 | 0.887 |
| LBP | Limon | 0.057 | 0.056 | 0.941 |
| LBP | **Yeşil limon** | **0.034** | **0.034** | **0.969** |
| HOG | Portakal 2 | 6.726 | 60.580 | 0.538 |
| HOG | Limon | 5.600 | **46.087** | 0.680 |
| HOG | **Yeşil limon** | **5.533** | 46.692 | **0.688** |
| SIFT | **Portakal 2** | **0.023** | **0.014** | **0.979** |
| SIFT | Limon | 0.078 | 0.166 | 0.803 |
| SIFT | Yeşil limon | 0.033 | 0.032 | 0.952 |

Kalın yazılanlar Portakal 1'e en yakın çıkanlar.

### Yorum

- Renk ve SIFT doğru sonucu verdi, en yakın bölge diğer portakal çıktı. Renkte aradaki fark daha belirgin.
- LBP ve HOG yanıldı, yeşil limonu daha yakın buldu. LBP renge bakmıyor, sadece dokuya bakıyor. HOG ise kenar yönüne bakıyor, iki portakal bölgesinde dilimlerin çizgileri farklı yönlere gidiyor.
- Farklı özniteliklerin uzaklıkları birbiriyle karşılaştırılamaz. Örneğin HOG'un 5.5'i ile rengin 0.4'ü aynı ölçekte değil, vektör uzunlukları ve normalleştirmeleri farklı.
- Üç ölçüt neredeyse hep aynı sıralamayı verdi. Yani burada hangi özniteliğin seçildiği, hangi ölçütün seçildiğinden daha önemli.
- Sadece 4 bölge denedim, genel bir sonuç çıkarmak için daha çok resim gerekir.
