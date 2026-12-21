# Sobel ve Prewitt Karşılaştırması

İki filtre de resimdeki parlaklık değişimine bakarak kenar bulur. Yatay ve dikey olmak üzere ikişer tane 3x3 filtreleri vardır. Ben önce resmi 3x3 Gauss ile hafif yumuşattım, sonra filtreleri gezdirdim. İki yönün sonucunu `sqrt(gx*gx + gy*gy)` ile birleştirdim.

Prewitt X:

    -1  0  1
    -1  0  1
    -1  0  1

Sobel X:

    -1  0  1
    -2  0  2
    -1  0  1

Tek fark ortadaki satır. Prewitt bütün komşulara aynı ağırlığı veriyor, Sobel ise merkeze yakın olanlara 2 kat ağırlık veriyor.

## Zar resmindeki sonuçlar

| | Prewitt | Sobel |
|---|---|---|
| Ortalama kenar değeri | 13.1 | 17.5 |
| En büyük kenar değeri | 392.6 | 526.8 |

Sobel'in değerleri yaklaşık 1.34 kat daha büyük çıktı. Bunun sebebi filtredeki sayıların toplamının daha büyük olması (Prewitt'te bir tarafın toplamı 3, Sobel'de 4). Yani Sobel resmi daha parlak görünüyor ama bu tek başına daha doğru olduğu anlamına gelmiyor. Eşik değeri seçerken buna dikkat etmek gerekiyor, aynı eşik ikisinde aynı sonucu vermez.

X yönündeki filtre dikey kenarları, Y yönündeki filtre yatay kenarları buldu. Zarların üstündeki yuvarlak noktalarda bu iyi görülüyor: X resminde noktaların sağ ve sol tarafı, Y resminde üst ve alt tarafı parlak.

## Doğruluk

Kenarları belli olan gürültülü bir test resmi oluşturup iki filtreyi en iyi eşikleriyle denedim. F1 değeri 1'e ne kadar yakınsa sonuç o kadar doğru.

| | Prewitt | Sobel |
|---|---|---|
| Gauss yok | 0.996 | 0.997 |
| 5x5 Gauss var | 0.969 | 0.970 |

Sobel çok az daha iyi ama fark neredeyse yok.

## Sonuç

- İki filtre de aynı kenarları buluyor, gözle bakınca tek belirgin fark Sobel'in daha parlak olması.
- Sobel merkeze daha çok ağırlık verdiği için teoride gürültüye biraz daha dayanıklı. Bu denemede fark çok küçük kaldı.
- İkisinde de kenarlar kalın çıkıyor.
- Hesap yükleri aynı, ikisi de 3x3 filtre.
