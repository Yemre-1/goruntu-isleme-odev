# X-ray Görüntülerinin Renklendirilmesi

HUMS X-ray veri setinin ThreatsRGB klasöründen 5 resim kullanıldı. Resimler önce gri tona çevrildi, sonra gri değere göre renklendirildi. `cikti_xray_1.png` ... `cikti_xray_5.png` resimlerinde solda orijinal, ortada gri, sağda yeni renklendirme var.

## Kullanılan palet

| Gri değer | Renk | Anlamı |
|---|---|---|
| 0 - 70 | Lacivert, mavi | X-ray'i çok tutan yerler (kalın metal) |
| 70 - 130 | Maviden yeşile | Orta yoğunluk |
| 130 - 200 | Yeşilden turuncuya | Az tutan yerler (plastik, kumaş gibi) |
| 200 - 255 | Turuncudan beyaza | Boş veya çok ince yerler |

Aradaki değerlerde renkler yavaş yavaş birbirine geçiyor.

## Neden bu palet?

- Güvenlik cihazlarında metal için mavi, organik maddeler için turuncu, ikisinin arası için yeşil yaygın olarak kullanılıyor. Operatör bu renklere alışkın.
- Göz, renk farkını gri ton farkından daha kolay seçiyor.
- Bıçak ve vida gibi yoğun cisimler koyu mavi olunca açık renkli arka planda hemen fark ediliyor.

## Orijinalle fark

| Resim | Ortalama fark (0-255) |
|---|---|
| 1 (pngImg_31) | 22.3 |
| 2 (pngImg_34) | 21.7 |
| 3 (pngImg_36) | 23.2 |
| 4 (pngImg_47) | 27.6 |
| 5 (pngImg_52) | 26.8 |

Farkın asıl sebebi bilgi kaybı. Orijinal görüntü çift enerjili cihazla çekilmiş. Cihaz iki farklı enerjideki ölçümü karşılaştırıp malzemenin türünü tahmin ediyor ve rengi ona göre veriyor. Gri resimde ise sadece ne kadar koyu olduğu bilgisi kalıyor.

Bu yüzden:

- 4. resimdeki şişe orijinalde turuncu, yeni resimde ortası yeşil. Şişe kalın olduğu için gri tonu koyulaşıyor.
- Bavulun iki uzun çubuğu orijinalde mavi, yeni resimde yeşil. İnce oldukları için orta gri görünüyorlar.
- Bıçaklarda da aynı durum var: kalın olanlar mavi kalıyor, ince olanlar yeşile dönüyor.
- Orijinaldeki mor çizgiler yeni resimde yeşil oldu.
- Arka plan orijinalde açık sarı, yeni resimde beyaza yakın. Arka plan resmin büyük kısmını kapladığı için bu da ortalama farkı artırıyor.

Yani yeni resimde renk malzemeyi değil yoğunluğu gösteriyor. Tehlikeli cisimlerin şekli rahat görülüyor ama sadece renge bakarak malzeme hakkında karar verilmemeli.

Kaynak: https://www.kaggle.com/datasets/orvile/hums-x-ray-dataset
