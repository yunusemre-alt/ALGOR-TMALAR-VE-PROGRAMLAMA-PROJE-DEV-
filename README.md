# Isıl Deney Simülasyonu

Bir malzeme mühendisinin laboratuvarda sekiz malzeme üzerinde yaptığı dokuz ısıl deneyi taklit eden, konsolda çalışan C programı. Bursa Teknik Üniversitesi Bilgisayar Mühendisliği, Algoritmalar ve Programlama dersinin proje ödevidir (2026-2027 Güz Dönemi).

**Hazırlayan:** Yunus Emre Aydın (bireysel çalışma)

## Ne yapar?

Program mühendisin adını ve sicil numarasını alır. Menüden seçilen deneyi alüminyum, bakır, demir, gümüş, altın, kurşun, titanyum ve cam için ayrı ayrı hesaplar. Sonuçları hizalı bir "deney tutanağı" olarak yazar, en yüksek ve en düşük sonucu veren malzemeyi belirtir ve sonucu kısaca yorumlar.

| No | Deney | Girdiler | Formül | Çıktı |
|---|---|---|---|---|
| 1 | Isı Miktarı | m, ΔT | Q = m·c·ΔT | J |
| 2 | Sıcaklık Değişimi | Q, m | ΔT = Q / (m·c) | °C |
| 3 | Kütle Ölçüm | V | m = ρ·V | kg |
| 4 | Isı Sığası | V | C = ρ·V·c | J/K |
| 5 | Boyca Uzama | L₀, ΔT | ΔL = L₀·α·ΔT, L = L₀ + ΔL | mm, m |
| 6 | Hacimce Genleşme | V₀, ΔT | ΔV = V₀·(3α)·ΔT | cm³ |
| 7 | Isı İletimi | A, d, T₁, T₂ | P = k·A·(T₁ − T₂) / d | W |
| 8 | Isıtıcı Süresi | m, ΔT, P | t = m·c·ΔT / P | s ve dk : sn |
| 9 | Isıl Denge (Kalorimetre) | m₁, T₁, m₂, T₂ | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) | °C |

## Derleme ve çalıştırma

Yalnızca standart C kütüphanesi kullanılır.

Linux ve macOS:

```
gcc -Wall -Wextra isil_deney_simulasyonu.c -o deney
./deney
```

Windows (MinGW):

```
gcc -Wall -Wextra isil_deney_simulasyonu.c -o deney.exe
deney.exe
```

- Ondalık sayılar nokta ile girilir: `0.5`
- Program Windows konsolunu UTF-8'e alır. Eski konsol pencerelerinde, yazılan addaki Türkçe harfler kaybolabilir; Windows Terminal kullanılması önerilir.

## Örnek çıktı

```
Seçiminiz: 1
Kütle m (kg): 1
Sıcaklık değişimi ΔT (°C): 10

================== DENEY TUTANAĞI ==================
Mühendis  : Ad Soyad
Sicil No  : 12345
Deney 1   : Isı Miktarı
Girdiler  : m = 1.00 kg, ΔT = 10.00 °C
----------------------------------------------------
Alüminyum : Q =      9000.00 J
Bakır     : Q =      3850.00 J
Demir     : Q =      4500.00 J
Gümüş     : Q =      2350.00 J
Altın     : Q =      1290.00 J
Kurşun    : Q =      1280.00 J
Titanyum  : Q =      5230.00 J
Cam       : Q =      8400.00 J
----------------------------------------------------
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
Yorum     : Cisim ısı aldı. Özgül ısısı büyük olan
            malzeme ısınmak için daha çok ısı ister.
```

## Girdi kuralları

- Kütle, uzunluk, alan, hacim, kalınlık ve güç negatif girilirse ternary operatörle mutlak değeri alınır.
- Sıcaklıklar, sıcaklık farkları ve Deney 2'deki Q negatif olabilir. Deney 8'de negatif ΔT kabul edilmez, yeniden istenir.
- Sıfıra bölmeye yol açan girişte uyarı verilir ve değer yeniden istenir.
- Menü dışı seçimde ya da sayı olmayan girişte uyarı verilir ve giriş yeniden istenir.
- Menüde `0` girilince yapılan deney sayısını gösteren oturum özeti yazılır ve program kapanır.

## Kod yapısı

- Malzeme verileri `struct` kullanılmadan beş paralel dizide tutulur ve fonksiyonlara pointer olarak gönderilir.
- Dizi elemanlarına yalnızca `*(dizi + i)` biçiminde erişilir.
- Her deney ayrı bir fonksiyondadır. Sonuç dizisi `malloc` ile ayrılır, NULL kontrolü yapılır ve yazdırma bitince `free` ile geri verilir.
- En yüksek ve en düşük sonuç, bütün deneylerin ortak kullandığı `enBuyukEnKucuk` fonksiyonuyla bulunur. Eşitlikte indisi küçük olan malzeme yazılır.

## Alınan yardım

Kodun ilk taslağı, NOVA şirketinin geliştirmekte olduğu ve henüz yayımlanmamış Prucer adlı dil modeliyle hazırlanmıştır. Taslaktaki hatalar Anthropic'in Claude adlı yapay zekâ aracıyla bulunmuş, kodun son hâli, testler ve bu dosya da aynı araçla hazırlanmıştır.
