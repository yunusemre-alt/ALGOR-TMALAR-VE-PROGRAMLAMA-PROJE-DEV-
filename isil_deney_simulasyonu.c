/*
 * ISIL DENEY SİMÜLASYONU
 * Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği
 * Algoritmalar ve Programlama, Proje Ödevi (2026-2027 Güz Dönemi)
 *
 * Hazırlayan : Yunus Emre Aydın (bireysel çalışma)
 * Yardım     : Alınan yardım, raporun 1.3 bölümünde belirtilmiştir.
 *
 * Program sekiz malzeme üzerinde dokuz ısıl deney yapar ve sonuçları
 * "deney tutanağı" biçiminde ekrana yazar.
 *
 * Derleme    : gcc -Wall -Wextra dosya_adi.c -o deney
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define METIN_BOYUTU   100
#define AD_GENISLIGI   9         /* en uzun ad "Alüminyum": 9 harf   */
#define C_SU           4186.0    /* suyun özgül ısısı, J/(kg.K)      */

#define CIZGI "----------------------------------------------------"

/* Girdi okuma ve doğrulama */
void satirOku(char *hedef, int boyut);
void metinOku(const char *istem, char *hedef);
int secimOku(void);
double sayiOku(const char *istem);
double buyuklukOku(const char *istem);
double sifirOlmayanOku(const char *istem);

/* Ortak işlemler */
double *sonucDizisiAyir(void);
void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis);

/* Ekrana yazdırma */
void menuYazdir(void);
void tutanakBasligi(const char *muhendis, const char *sicilNo);
void girdiYazdir(const char *sembol, const double *deger, const char *birim);
void adYazdir(const char *ad);
void sonuclariYazdir(const char **malzemeler, const double *sonuclar,
                     const char *sembol, const char *birim);
void enleriYazdir(const char **malzemeler, const double *sonuclar,
                  const char *birim);
void oturumOzeti(const char *muhendis, const char *sicilNo, int deneySayisi);

/* Deneyler: başarılıysa 1, bellek ayrılamazsa 0 döndürür */
int deney1IsiMiktari(const char **malzemeler, const double *c,
                     const double *m, const double *dT);
int deney2SicaklikDegisimi(const char **malzemeler, const double *c,
                           const double *Q, const double *m);
int deney3KutleOlcum(const char **malzemeler, const double *ro,
                     const double *V);
int deney4IsiSigasi(const char **malzemeler, const double *ro,
                    const double *c, const double *V);
int deney5BoycaUzama(const char **malzemeler, const double *alfa,
                     const double *L0, const double *dT);
int deney6HacimceGenlesme(const char **malzemeler, const double *alfa,
                          const double *V0, const double *dT);
int deney7IsiIletimi(const char **malzemeler, const double *k,
                     const double *A, const double *d,
                     const double *T1, const double *T2);
int deney8IsiticiSuresi(const char **malzemeler, const double *c,
                        const double *m, const double *dT, const double *P);
int deney9IsilDenge(const char **malzemeler, const double *c,
                    const double *m1, const double *T1,
                    const double *m2, const double *T2);

int main(void)
{
    /* Paralel diziler: aynı indis her dizide aynı malzemeyi gösterir. */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] =        /* c, J/(kg.K)    */
        { 900, 385, 450, 235, 129, 128, 523, 840 };
    const double ozkutle[MALZEME_SAYISI] =         /* ro, kg/m3      */
        { 2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500 };
    const double uzamaKatsayisi[MALZEME_SAYISI] =  /* alfa, 1/K      */
        { 23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6 };
    const double isiIletkenligi[MALZEME_SAYISI] =  /* k, W/(m.K)     */
        { 237, 401, 80, 429, 318, 35, 22, 1.0 };

    char muhendis[METIN_BOYUTU];
    char sicilNo[METIN_BOYUTU];
    int secim;
    int deneySayisi = 0;
    double m, dT, Q, V, L0, V0, A, d, P, T1, T2, m1, m2;

#ifdef _WIN32
    system("chcp 65001 > nul");  /* Windows konsolunda Türkçe karakterler */
#endif

    printf("============== ISIL DENEY SİMÜLASYONU ==============\n");
    metinOku("Mühendisin adı soyadı", muhendis);
    metinOku("Laboratuvar sicil no", sicilNo);

    do {
        menuYazdir();
        secim = secimOku();

        switch (secim) {
        case 1:
            m = buyuklukOku("Kütle m (kg)");
            dT = sayiOku("Sıcaklık değişimi ΔT (°C)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney1IsiMiktari(malzemeler, ozgulIsi, &m, &dT);
            break;
        case 2:
            Q = sayiOku("Verilen ısı Q (J)");
            m = sifirOlmayanOku("Kütle m (kg)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney2SicaklikDegisimi(malzemeler, ozgulIsi,
                                                  &Q, &m);
            break;
        case 3:
            V = buyuklukOku("Hacim V (m³)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney3KutleOlcum(malzemeler, ozkutle, &V);
            break;
        case 4:
            V = buyuklukOku("Hacim V (m³)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney4IsiSigasi(malzemeler, ozkutle, ozgulIsi, &V);
            break;
        case 5:
            L0 = buyuklukOku("İlk boy L0 (m)");
            dT = sayiOku("Sıcaklık değişimi ΔT (°C)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney5BoycaUzama(malzemeler, uzamaKatsayisi,
                                            &L0, &dT);
            break;
        case 6:
            V0 = buyuklukOku("İlk hacim V0 (m³)");
            dT = sayiOku("Sıcaklık değişimi ΔT (°C)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney6HacimceGenlesme(malzemeler, uzamaKatsayisi,
                                                 &V0, &dT);
            break;
        case 7:
            A = buyuklukOku("Levha alanı A (m²)");
            d = sifirOlmayanOku("Levha kalınlığı d (m)");
            T1 = sayiOku("Sıcak taraf T1 (°C)");
            T2 = sayiOku("Soğuk taraf T2 (°C)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney7IsiIletimi(malzemeler, isiIletkenligi,
                                            &A, &d, &T1, &T2);
            break;
        case 8:
            m = buyuklukOku("Kütle m (kg)");
            dT = sayiOku("Sıcaklık artışı ΔT (°C)");
            while (dT < 0) {
                printf("Uyarı: Isıtıcı soğutamaz, ΔT negatif olamaz.\n");
                dT = sayiOku("Sıcaklık artışı ΔT (°C)");
            }
            P = sifirOlmayanOku("Isıtıcı gücü P (W)");
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney8IsiticiSuresi(malzemeler, ozgulIsi,
                                               &m, &dT, &P);
            break;
        case 9:
            m1 = buyuklukOku("Malzeme kütlesi m1 (kg)");
            T1 = sayiOku("Malzeme sıcaklığı T1 (°C)");
            m2 = buyuklukOku("Su kütlesi m2 (kg)");
            T2 = sayiOku("Su sıcaklığı T2 (°C)");
            while (m1 == 0 && m2 == 0) {
                printf("Uyarı: m1 ve m2 birlikte sıfır olamaz.\n");
                m1 = buyuklukOku("Malzeme kütlesi m1 (kg)");
                m2 = buyuklukOku("Su kütlesi m2 (kg)");
            }
            tutanakBasligi(muhendis, sicilNo);
            deneySayisi += deney9IsilDenge(malzemeler, ozgulIsi,
                                           &m1, &T1, &m2, &T2);
            break;
        case 0:
            break;  /* döngü koşulu programı bitirir */
        }
    } while (secim != 0);

    oturumOzeti(muhendis, sicilNo, deneySayisi);
    return 0;
}

/* ------------------------------------------------------------------ */
/* Girdi okuma ve doğrulama                                           */
/* ------------------------------------------------------------------ */

/* Klavyeden satır sonuna kadar okur, diziye sığmayan karakterleri atar ve
   sondaki boşlukları siler. Eski Windows konsolları Türkçe harfi 0 baytı
   olarak verebildiği için 0 atlanır. Girdi tümüyle biterse (Ctrl+D /
   Ctrl+Z) program düzgünce kapanır. */
void satirOku(char *hedef, int boyut)
{
    int karakter;
    int uzunluk = 0;

    fflush(stdout);
    karakter = getchar();
    if (karakter == EOF) {
        printf("\nGirdi sona erdi, program kapatılıyor.\n");
        exit(EXIT_SUCCESS);
    }
    while (karakter != '\n' && karakter != EOF) {
        if (karakter != 0 && uzunluk < boyut - 1) {
            *(hedef + uzunluk) = (char)karakter;
            uzunluk++;
        }
        karakter = getchar();
    }
    while (uzunluk > 0 && strchr(" \t\r", *(hedef + uzunluk - 1)) != NULL) {
        uzunluk--;
    }
    *(hedef + uzunluk) = '\0';
}

/* Ad ve sicil numarası için: boş bırakılırsa yeniden ister. */
void metinOku(const char *istem, char *hedef)
{
    printf("%s: ", istem);
    satirOku(hedef, METIN_BOYUTU);
    while (*hedef == '\0') {
        printf("Uyarı: Bu alan boş bırakılamaz.\n%s: ", istem);
        satirOku(hedef, METIN_BOYUTU);
    }
}

/* Menü seçimini okur; 0-9 dışındaki girişlerde uyarır ve yeniden ister. */
int secimOku(void)
{
    char satir[METIN_BOYUTU];
    char *son;       /* çevrilemeyen ilk karakteri gösterir */
    long secim;

    while (1) {
        printf("Seçiminiz: ");
        satirOku(satir, METIN_BOYUTU);
        secim = strtol(satir, &son, 10);
        if (son != satir && *son == '\0' && secim >= 0 && secim <= 9) {
            return (int)secim;
        }
        printf("Uyarı: \"%s\" menüde yok, 0-9 arası giriniz.\n", satir);
    }
}

/* Bir sayı okur; girilen metin sayı değilse uyarır ve yeniden ister. */
double sayiOku(const char *istem)
{
    char satir[METIN_BOYUTU];
    char *son;
    double deger;

    while (1) {
        printf("%s: ", istem);
        satirOku(satir, METIN_BOYUTU);
        deger = strtod(satir, &son);
        if (son != satir && *son == '\0') {
            return deger;
        }
        printf("Uyarı: Bir sayı giriniz (ondalık için nokta: 0.5).\n");
    }
}

/* Kütle, uzunluk, alan, hacim, kalınlık ve güç negatif olamaz.
   Negatif girilen değer ternary operatörle mutlak değere çevrilir. */
double buyuklukOku(const char *istem)
{
    double deger = sayiOku(istem);

    printf("%s", (deger < 0)
                 ? "Uyarı: Negatif olamaz, mutlak değeri alındı.\n" : "");
    deger = (deger < 0) ? -deger : deger;
    return deger;
}

/* Formülde paydaya gelen büyüklükler için: sıfırı kabul etmez. */
double sifirOlmayanOku(const char *istem)
{
    double deger = buyuklukOku(istem);

    while (deger == 0) {
        printf("Uyarı: Sıfır olamaz (sıfıra bölme), yeniden giriniz.\n");
        deger = buyuklukOku(istem);
    }
    return deger;
}

/* ------------------------------------------------------------------ */
/* Ortak işlemler                                                     */
/* ------------------------------------------------------------------ */

/* Sekiz elemanlı sonuç dizisini ayırır; ayrılamazsa uyarır, NULL döner.
   Diziyi kullanan deney, yazdırma bitince free ile geri verir. */
double *sonucDizisiAyir(void)
{
    double *dizi = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (dizi == NULL) {
        printf("Uyarı: Bellek ayrılamadı, deney yapılamadı.\n");
    }
    return dizi;
}

/* En büyük ve en küçük sonucun indisini bulur. Karşılaştırma işaretlidir.
   Eşitlikte indis değişmediği için küçük indisli malzeme kalır. */
void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Ekrana yazdırma                                                    */
/* ------------------------------------------------------------------ */

void menuYazdir(void)
{
    printf("\n=================== DENEY MENÜSÜ ===================\n");
    printf(" 1. Isı Miktarı Deneyi\n");
    printf(" 2. Sıcaklık Değişimi Deneyi\n");
    printf(" 3. Kütle Ölçüm Deneyi\n");
    printf(" 4. Isı Sığası Deneyi\n");
    printf(" 5. Boyca Uzama Deneyi\n");
    printf(" 6. Hacimce Genleşme Deneyi\n");
    printf(" 7. Isı İletimi Deneyi\n");
    printf(" 8. Isıtıcı Süresi Deneyi\n");
    printf(" 9. Isıl Denge (Kalorimetre) Deneyi\n");
    printf(" 0. Çıkış\n");
    printf("%s\n", CIZGI);
}

void tutanakBasligi(const char *muhendis, const char *sicilNo)
{
    printf("\n================== DENEY TUTANAĞI ==================\n");
    printf("Mühendis  : %s\n", muhendis);
    printf("Sicil No  : %s\n", sicilNo);
}

/* Girilen değeri birimiyle yazar. İki basamak yetiyorsa 1.00 biçimini,
   yetmiyorsa (örn. 0.001 m³) değerin tamamını kullanır. */
void girdiYazdir(const char *sembol, const double *deger, const char *birim)
{
    char metin[METIN_BOYUTU];

    snprintf(metin, METIN_BOYUTU, "%.2f", *deger);
    if (strtod(metin, NULL) != *deger) {
        snprintf(metin, METIN_BOYUTU, "%.10g", *deger);
    }
    printf("%s = %s %s", sembol, metin, birim);
}

/* Malzeme adını sütuna hizalı yazar. UTF-8'de ü, ş, ı gibi harfler 2 bayt
   tuttuğu için %-9s hizayı bozar; bu yüzden harfler sayılır. İkinci baytlar
   10xxxxxx biçimindedir ve sayıma katılmaz. */
void adYazdir(const char *ad)
{
    const char *p;
    int harf = 0;

    for (p = ad; *p != '\0'; p++) {
        harf += ((*p & 0xC0) != 0x80) ? 1 : 0;
    }
    printf("%s%*s", ad, AD_GENISLIGI - harf, "");
}

/* Sonuç dizisini malzeme malzeme alt alta yazar. */
void sonuclariYazdir(const char **malzemeler, const double *sonuclar,
                     const char *sembol, const char *birim)
{
    int i;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        adYazdir(*(malzemeler + i));
        printf(" : %s = %12.2f %s\n", sembol, *(sonuclar + i), birim);
    }
}

void enleriYazdir(const char **malzemeler, const double *sonuclar,
                  const char *birim)
{
    int maxIndis, minIndis;

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("%s\n", CIZGI);
    printf("En yüksek : %s (%.2f %s)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En düşük  : %s (%.2f %s)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

void oturumOzeti(const char *muhendis, const char *sicilNo, int deneySayisi)
{
    printf("\n=================== OTURUM ÖZETİ ===================\n");
    printf("Mühendis             : %s\n", muhendis);
    printf("Sicil No             : %s\n", sicilNo);
    printf("Yapılan deney sayısı : %d\n", deneySayisi);
    printf("Program sonlandırıldı.\n");
}

/* ------------------------------------------------------------------ */
/* Deneyler                                                           */
/* ------------------------------------------------------------------ */

/* Deney 1: Q = m.c.ΔT */
int deney1IsiMiktari(const char **malzemeler, const double *c,
                     const double *m, const double *dT)
{
    int i;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
    }

    printf("Deney 1   : Isı Miktarı\nGirdiler  : ");
    girdiYazdir("m", m, "kg, ");
    girdiYazdir("ΔT", dT, "°C\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "Q", "J");
    enleriYazdir(malzemeler, sonuclar, "J");

    if (*sonuclar > 0) {
        printf("Yorum     : Cisim ısı aldı. Özgül ısısı büyük olan\n"
               "            malzeme ısınmak için daha çok ısı ister.\n");
    } else if (*sonuclar < 0) {
        printf("Yorum     : Cisim ısı verdi. Özgül ısısı büyük olan\n"
               "            malzeme soğurken daha çok ısı verir.\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadı.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 2: ΔT = Q / (m.c) */
int deney2SicaklikDegisimi(const char **malzemeler, const double *c,
                           const double *Q, const double *m)
{
    int i;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    printf("Deney 2   : Sıcaklık Değişimi\nGirdiler  : ");
    girdiYazdir("Q", Q, "J, ");
    girdiYazdir("m", m, "kg\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "ΔT", "°C");
    enleriYazdir(malzemeler, sonuclar, "°C");

    if (*sonuclar > 0) {
        printf("Yorum     : Cisim ısı aldı ve ısındı. Özgül ısısı\n"
               "            küçük olan malzeme daha çok ısınır.\n");
    } else if (*sonuclar < 0) {
        printf("Yorum     : Cisim ısı verdi ve soğudu. Özgül ısısı\n"
               "            küçük olan malzeme daha çok soğur.\n");
    } else {
        printf("Yorum     : Isı verilmedi, sıcaklık değişmedi.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 3: m = ro.V */
int deney3KutleOlcum(const char **malzemeler, const double *ro,
                     const double *V)
{
    int i;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(ro + i)) * (*V);
    }

    printf("Deney 3   : Kütle Ölçüm\nGirdiler  : ");
    girdiYazdir("V", V, "m³\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "m", "kg");
    enleriYazdir(malzemeler, sonuclar, "kg");

    if (*sonuclar > 0) {
        printf("Yorum     : Hacimler eşit, kütleyi özkütle belirler.\n"
               "            Özkütlesi büyük malzeme daha ağırdır.\n");
    } else {
        printf("Yorum     : Hacim sıfır olduğundan kütle de sıfırdır.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 4: önce m = ro.V, sonra C = m.c */
int deney4IsiSigasi(const char **malzemeler, const double *ro,
                    const double *c, const double *V)
{
    int i;
    double kutle;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(ro + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
    }

    printf("Deney 4   : Isı Sığası\nGirdiler  : ");
    girdiYazdir("V", V, "m³\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "C", "J/K");
    enleriYazdir(malzemeler, sonuclar, "J/K");

    if (*sonuclar > 0) {
        printf("Yorum     : Isı sığası büyük olan numune 1 K ısınmak\n"
               "            için daha çok ısı ister, geç ısınır.\n");
    } else {
        printf("Yorum     : Hacim sıfır, ısı sığası da sıfırdır.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 5: ΔL = L0.alfa.ΔT (mm olarak saklanır), L = L0 + ΔL */
int deney5BoycaUzama(const char **malzemeler, const double *alfa,
                     const double *L0, const double *dT)
{
    int i;
    double sonBoy;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*L0) * (*(alfa + i)) * (*dT) * 1000;  /* m -> mm */
    }

    printf("Deney 5   : Boyca Uzama\nGirdiler  : ");
    girdiYazdir("L0", L0, "m, ");
    girdiYazdir("ΔT", dT, "°C\n");
    printf("%s\n", CIZGI);
    for (i = 0; i < MALZEME_SAYISI; i++) {
        sonBoy = *L0 + *(sonuclar + i) / 1000;                   /* mm -> m */
        adYazdir(*(malzemeler + i));
        printf(" : ΔL = %8.2f mm   L = %.6f m\n", *(sonuclar + i), sonBoy);
    }
    enleriYazdir(malzemeler, sonuclar, "mm");

    if (*sonuclar > 0) {
        printf("Yorum     : Çubuk uzadı. Uzama katsayısı büyük olan\n"
               "            malzemenin boyu daha çok artar.\n");
    } else if (*sonuclar < 0) {
        printf("Yorum     : Çubuk kısaldı. Uzama katsayısı büyük\n"
               "            olan malzemenin boyu daha çok azalır.\n");
    } else {
        printf("Yorum     : Çubuğun boyu değişmedi.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 6: ΔV = V0.(3.alfa).ΔT (cm³ olarak saklanır) */
int deney6HacimceGenlesme(const char **malzemeler, const double *alfa,
                          const double *V0, const double *dT)
{
    int i;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*V0) * (3 * (*(alfa + i))) * (*dT)
                          * 1e6;                              /* m³ -> cm³ */
    }

    printf("Deney 6   : Hacimce Genleşme\nGirdiler  : ");
    girdiYazdir("V0", V0, "m³, ");
    girdiYazdir("ΔT", dT, "°C\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "ΔV", "cm³");
    enleriYazdir(malzemeler, sonuclar, "cm³");

    if (*sonuclar > 0) {
        printf("Yorum     : Cisim genleşti. Hacim üç boyutta arttığı\n"
               "            için katsayı yaklaşık 3α alınır.\n");
    } else if (*sonuclar < 0) {
        printf("Yorum     : Cisim büzüldü. Hacim üç boyutta azaldığı\n"
               "            için katsayı yaklaşık 3α alınır.\n");
    } else {
        printf("Yorum     : Cismin hacmi değişmedi.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 7: P = k.A.(T1 - T2) / d */
int deney7IsiIletimi(const char **malzemeler, const double *k,
                     const double *A, const double *d,
                     const double *T1, const double *T2)
{
    int i;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(k + i)) * (*A) * (*T1 - *T2) / (*d);
    }

    printf("Deney 7   : Isı İletimi\nGirdiler  : ");
    girdiYazdir("A", A, "m², ");
    girdiYazdir("d", d, "m,\n            ");
    girdiYazdir("T1", T1, "°C, ");
    girdiYazdir("T2", T2, "°C\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "P", "W");
    enleriYazdir(malzemeler, sonuclar, "W");

    if (*sonuclar > 0) {
        printf("Yorum     : Isı T1 tarafından T2 tarafına geçti.\n"
               "            İletkenliği (k) büyük olan malzeme\n"
               "            ısıyı daha hızlı iletir.\n");
    } else if (*sonuclar < 0) {
        printf("Yorum     : T1 < T2 olduğu için ısı ters yönde, T2\n"
               "            tarafından T1 tarafına geçti (P < 0).\n");
    } else {
        printf("Yorum     : Levhadan ısı geçişi olmadı.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 8: t = m.c.ΔT / P */
int deney8IsiticiSuresi(const char **malzemeler, const double *c,
                        const double *m, const double *dT, const double *P)
{
    int i;
    double sure, dakika, saniye;
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT) / (*P);
    }

    printf("Deney 8   : Isıtıcı Süresi\nGirdiler  : ");
    girdiYazdir("m", m, "kg, ");
    girdiYazdir("ΔT", dT, "°C,\n            ");
    girdiYazdir("P", P, "W\n");
    printf("%s\n", CIZGI);
    for (i = 0; i < MALZEME_SAYISI; i++) {
        /* Önce iki basamağa yuvarla: 59.999 s "60.00 sn" diye yazılmasın. */
        sure = (double)(long long)(*(sonuclar + i) * 100 + 0.5) / 100;
        dakika = (double)(long long)(sure / 60);   /* tam dakika kısmı */
        saniye = sure - dakika * 60;               /* kalan saniye     */
        adYazdir(*(malzemeler + i));
        printf(" : t = %10.2f s  (%.0f dk : %05.2f sn)\n",
               *(sonuclar + i), dakika, saniye);
    }
    enleriYazdir(malzemeler, sonuclar, "s");

    if (*sonuclar > 0) {
        printf("Yorum     : Güç aynı olduğundan özgül ısısı büyük\n"
               "            olan malzeme daha geç ısınır.\n");
    } else {
        printf("Yorum     : Isıtmaya gerek yok, süre sıfırdır.\n");
    }

    free(sonuclar);
    return 1;
}

/* Deney 9: Tson = (m1.c.T1 + m2.c_su.T2) / (m1.c + m2.c_su) */
int deney9IsilDenge(const char **malzemeler, const double *c,
                    const double *m1, const double *T1,
                    const double *m2, const double *T2)
{
    int i;
    /* Sıcaklıklar eşitse ya da bir kütle sıfırsa ısı alışverişi olmaz. */
    int alisverisVar = (*T1 != *T2 && *m1 != 0 && *m2 != 0);
    double *sonuclar = sonucDizisiAyir();

    if (sonuclar == NULL) {
        return 0;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        if (alisverisVar) {
            *(sonuclar + i) =
                ((*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2)) /
                ((*m1) * (*(c + i)) + (*m2) * C_SU);
        } else {
            /* Sonuç doğrudan bilinir; bölme yapılmaz ki yuvarlama hatası
               eşit sonuçları farklı göstermesin. */
            *(sonuclar + i) = (*m1 == 0) ? *T2 : *T1;
        }
    }

    printf("Deney 9   : Isıl Denge (Kalorimetre)\nGirdiler  : ");
    girdiYazdir("m1", m1, "kg, ");
    girdiYazdir("T1", T1, "°C,\n            ");
    girdiYazdir("m2", m2, "kg, ");
    girdiYazdir("T2", T2, "°C\n");
    printf("%s\n", CIZGI);
    sonuclariYazdir(malzemeler, sonuclar, "T_son", "°C");
    enleriYazdir(malzemeler, sonuclar, "°C");

    if (!alisverisVar) {
        printf("Yorum     : Isı alışverişi olmadı.\n");
    } else if (*T1 > *T2) {
        printf("Yorum     : Malzeme ısı verdi, su ısı aldı.\n"
               "            Denge ısı sığası büyük tarafa yakındır.\n");
    } else {
        printf("Yorum     : Malzeme ısı aldı, su ısı verdi.\n"
               "            Denge ısı sığası büyük tarafa yakındır.\n");
    }

    free(sonuclar);
    return 1;
}
