#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* ================= ORTAK YARDIMCI FONKSIYONLAR ================= */

void satirTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* Gecerli bir sayi okunana kadar sorar. mutlakYap = 1 ise negatif deger ternary ile mutlak degere cevrilir. */
double sayiOku(const char *soru, int mutlakYap) {
    double x;
    int r;
    printf("%s", soru);
    while ((r = scanf("%lf", &x)) != 1) {
        if (r == EOF) {
            printf("\n[HATA] Girdi sonlandi, program kapatiliyor.\n");
            exit(1);
        }
        satirTemizle();
        printf("[UYARI] Gecerli bir sayi giriniz: ");
    }
    satirTemizle();
    return mutlakYap ? ((x < 0) ? -x : x) : x;
}

/* Sifir olamayacak (kutle, kalinlik, guc) degerler icin: sifir girilirse uyarip yeniden ister. */
double sifirdanFarkliOku(const char *soru, const char *uyari) {
    double x;
    do {
        x = sayiOku(soru, 1);
        if (x == 0) printf("%s\n", uyari);
    } while (x == 0);
    return x;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}

/* En yuksek / en dusuk malzemeyi bulur ve ekrana yazdirir. */
void ozetYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim) {
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("--------------------------------------------\n");
    printf("En yuksek   : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk    : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
    printf("============================================\n");
}

void tutanakBasligiYazdir(const char *ad, const char *sicil, int deneyNo, const char *deneyBilgisi) {
    printf("\n============== DENEY TUTANAGI ==============\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
    printf("Deney %d  : %s\n", deneyNo, deneyBilgisi);
    printf("--------------------------------------------\n");
}

/* Secilen deneyin girdilerini okuyup g dizisine yazar (g pointer olarak gonderilir). */
void girdileriOku(int deney, double *g) {
    printf("\n--- Deney %d girdileri ---\n", deney);
    switch (deney) {
        case 1:
            *g = sayiOku("Cismin kutlesi m (kg)          : ", 1);
            *(g + 1) = sayiOku("Sicaklik degisimi dT (C)     : ", 0);
            break;
        case 2:
            *g = sayiOku("Cisme verilen/alinan isi Q (J) : ", 0);
            *(g + 1) = sifirdanFarkliOku("Cismin kutlesi m (kg)          : ",
                                         "[UYARI] Kutle sifir olamaz! Lutfen yeniden giriniz.");
            break;
        case 3:
        case 4:
            *g = sayiOku("Numunenin hacmi V (m^3)        : ", 1);
            break;
        case 5:
            *g = sayiOku("Cubugun ilk boyu L0 (m)        : ", 1);
            *(g + 1) = sayiOku("Sicaklik degisimi dT (C)     : ", 0);
            break;
        case 6:
            *g = sayiOku("Cismin ilk hacmi V0 (m^3)      : ", 1);
            *(g + 1) = sayiOku("Sicaklik degisimi dT (C)     : ", 0);
            break;
        case 7:
            *g = sayiOku("Levhanin alani A (m^2)         : ", 1);
            *(g + 1) = sifirdanFarkliOku("Levhanin kalinligi d (m)       : ",
                                         "[UYARI] Kalinlik sifir olamaz! Lutfen yeniden giriniz.");
            *(g + 2) = sayiOku("Sicak taraf sicakligi T1 (C) : ", 0);
            *(g + 3) = sayiOku("Soguk taraf sicakligi T2 (C) : ", 0);
            break;
        case 8:
            *g = sayiOku("Cismin kutlesi m (kg)          : ", 1);
            do {
                *(g + 1) = sayiOku("Istenen sicaklik artisi dT (C) : ", 0);
                if (*(g + 1) < 0) printf("[UYARI] Isitici sogutma yapamaz! dT negatif olamaz, yeniden giriniz.\n");
            } while (*(g + 1) < 0);
            *(g + 2) = sifirdanFarkliOku("Isiticinin gucu P (W)          : ",
                                         "[UYARI] Isitici gucu sifir olamaz! Lutfen yeniden giriniz.");
            break;
        case 9:
            do {
                *g = sayiOku("Malzeme kutlesi m1 (kg)        : ", 1);
                *(g + 1) = sayiOku("Suyun kutlesi m2 (kg)          : ", 1);
                if (*g == 0 && *(g + 1) == 0) printf("[UYARI] m1 ve m2 ayni anda sifir olamaz! Yeniden giriniz.\n");
            } while (*g == 0 && *(g + 1) == 0);
            *(g + 2) = sayiOku("Malzeme ilk sicakligi T1 (C)  : ", 0);
            *(g + 3) = sayiOku("Suyun ilk sicakligi T2 (C)    : ", 0);
            break;
    }
}

/* ======================= DENEY FONKSIYONLARI ======================= */

void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double m = *g, dT = *(g + 1);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = m * (*(c + i)) * dT;

    snprintf(baslik, sizeof(baslik), "Isi Miktari (m = %.2f kg, dT = %.2f C)", m, dT);
    tutanakBasligiYazdir(ad, sicil, 1, baslik);
    const char *yorum = (dT < 0) ? " (cisim isi verdi)" : ((dT > 0) ? " (cisim isi aldi)" : " (isi alisverisi olmadi)");
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : Q = %12.2f J%s\n", *(malzemeler + i), *(sonuclar + i), yorum);
    ozetYazdir(malzemeler, sonuclar, "J");
    free(sonuclar);
}

void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double Q = *g, m = *(g + 1);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = Q / (m * (*(c + i)));

    snprintf(baslik, sizeof(baslik), "Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)", Q, m);
    tutanakBasligiYazdir(ad, sicil, 2, baslik);
    const char *yorum = (Q < 0) ? " (sicaklik dustu)" : ((Q > 0) ? " (sicaklik artti)" : " (sicaklik degismedi)");
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : dT = %12.2f C%s\n", *(malzemeler + i), *(sonuclar + i), yorum);
    ozetYazdir(malzemeler, sonuclar, "C");
    free(sonuclar);
}

void deney3_KutleOlcum(const char * const *malzemeler, const double *rho, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double V = *g;
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = (*(rho + i)) * V;

    snprintf(baslik, sizeof(baslik), "Kutle Olcumu (V = %.2f m^3)", V);
    tutanakBasligiYazdir(ad, sicil, 3, baslik);
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : m = %14.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    ozetYazdir(malzemeler, sonuclar, "kg");
    free(sonuclar);
}

void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double V = *g;
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double m = (*(rho + i)) * V;          /* once kutle */
        *(sonuclar + i) = m * (*(c + i));     /* sonra isi sigasi */
    }

    snprintf(baslik, sizeof(baslik), "Isi Sigasi (V = %.2f m^3)", V);
    tutanakBasligiYazdir(ad, sicil, 4, baslik);
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : C = %14.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    ozetYazdir(malzemeler, sonuclar, "J/K");
    free(sonuclar);
}

void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double L0 = *g, dT = *(g + 1);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = L0 * (*(alpha + i)) * dT * 1000.0;  /* dL (mm) */

    snprintf(baslik, sizeof(baslik), "Boyca Uzama (L0 = %.2f m, dT = %.2f C)", L0, dT);
    tutanakBasligiYazdir(ad, sicil, 5, baslik);
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : dL = %8.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L0 + *(sonuclar + i) / 1000.0);
    ozetYazdir(malzemeler, sonuclar, "mm");
    free(sonuclar);
}

void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double V0 = *g, dT = *(g + 1);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = V0 * (3.0 * (*(alpha + i))) * dT * 1e6;  /* dV (cm^3) */

    snprintf(baslik, sizeof(baslik), "Hacimce Genlesme (V0 = %.2f m^3, dT = %.2f C)", V0, dT);
    tutanakBasligiYazdir(ad, sicil, 6, baslik);
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : dV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    ozetYazdir(malzemeler, sonuclar, "cm^3");
    free(sonuclar);
}

void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double A = *g, d = *(g + 1), T1 = *(g + 2), T2 = *(g + 3);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;

    snprintf(baslik, sizeof(baslik), "Isi Iletimi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)", A, d, T1, T2);
    tutanakBasligiYazdir(ad, sicil, 7, baslik);
    const char *yon = (T1 > T2) ? " (T1 -> T2 yonunde isi akisi)" : ((T1 < T2) ? " (T2 -> T1 yonunde ters isi akisi)" : " (isi akisi yok)");
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : P = %12.2f W%s\n", *(malzemeler + i), *(sonuclar + i), yon);
    ozetYazdir(malzemeler, sonuclar, "W");
    free(sonuclar);
}

void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double m = *g, dT = *(g + 1), P = *(g + 2);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) *(sonuclar + i) = (m * (*(c + i)) * dT) / P;

    snprintf(baslik, sizeof(baslik), "Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)", m, dT, P);
    tutanakBasligiYazdir(ad, sicil, 8, baslik);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double t = *(sonuclar + i);
        long long tam = (long long)(t + 0.5);   /* tam saniyeye yuvarla: 60 sn tasmasi olmaz */
        printf("%-11s : t = %12.2f s (%lld dk : %02lld sn)\n", *(malzemeler + i), t, tam / 60, tam % 60);
    }
    ozetYazdir(malzemeler, sonuclar, "s");
    free(sonuclar);
}

void deney9_IsilDenge(const char * const *malzemeler, const double *c, const double *g, const char *ad, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("\n[HATA] Bellek tahsis edilemedi!\n"); return; }
    double m1 = *g, m2 = *(g + 1), T1 = *(g + 2), T2 = *(g + 3);
    char baslik[256];

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double mc = m1 * (*(c + i));
        *(sonuclar + i) = (mc * T1 + m2 * C_SU * T2) / (mc + m2 * C_SU);
    }

    snprintf(baslik, sizeof(baslik), "Isil Denge (m1 = %.2f kg, T1 = %.2f C | m2 = %.2f kg, T2 = %.2f C)", m1, T1, m2, T2);
    tutanakBasligiYazdir(ad, sicil, 9, baslik);
    const char *durum;
    if (T1 > T2)      durum = "malzeme isi verdi, su isi aldi";
    else if (T1 < T2) durum = "su isi verdi, malzeme isi aldi";
    else              durum = "isi alisverisi olmadi";
    printf("Isil Durum  : %s\n", durum);
    printf("--------------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++)
        printf("%-11s : T_son = %8.2f C\n", *(malzemeler + i), *(sonuclar + i));
    ozetYazdir(malzemeler, sonuclar, "C");
    free(sonuclar);
}

/* ============================== MAIN ============================== */

int main(void) {
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double c[MALZEME_SAYISI]     = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    const double rho[MALZEME_SAYISI]   = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    const double alpha[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double k[MALZEME_SAYISI]     = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendisAdi[100], sicilNo[50];
    double girdi[4];
    int secim, r, yapilanDeneySayisi = 0;

    printf("==================================================\n");
    printf("   MALZEME MUHENDISLIGI LABORATUVAR SIMULASYONU   \n");
    printf("==================================================\n");
    printf("Muhendisin Adi Soyadi : ");
    fgets(muhendisAdi, sizeof(muhendisAdi), stdin);
    *(muhendisAdi + strcspn(muhendisAdi, "\n")) = '\0';
    printf("Laboratuvar Sicil No  : ");
    fgets(sicilNo, sizeof(sicilNo), stdin);
    *(sicilNo + strcspn(sicilNo, "\n")) = '\0';

    do {
        printf("\n================ DENEY MENUSU ================\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis ve Oturum Ozeti\n");
        printf("==============================================\n");
        printf("Seciminiz (0-9): ");

        r = scanf("%d", &secim);
        satirTemizle();
        if (r == EOF) secim = 0;
        else if (r != 1) secim = -1;

        if (secim < 0 || secim > 9) {
            printf("\n[UYARI] Gecersiz secim! Lutfen 0 ile 9 arasinda bir deger giriniz.\n");
            continue;
        }

        if (secim != 0) {
            girdileriOku(secim, girdi);
            yapilanDeneySayisi++;
        }

        switch (secim) {
            case 1: deney1_IsiMiktari(malzemeler, c, girdi, muhendisAdi, sicilNo); break;
            case 2: deney2_SicaklikDegisimi(malzemeler, c, girdi, muhendisAdi, sicilNo); break;
            case 3: deney3_KutleOlcum(malzemeler, rho, girdi, muhendisAdi, sicilNo); break;
            case 4: deney4_IsiSigasi(malzemeler, rho, c, girdi, muhendisAdi, sicilNo); break;
            case 5: deney5_BoycaUzama(malzemeler, alpha, girdi, muhendisAdi, sicilNo); break;
            case 6: deney6_HacimceGenlesme(malzemeler, alpha, girdi, muhendisAdi, sicilNo); break;
            case 7: deney7_IsiIletimi(malzemeler, k, girdi, muhendisAdi, sicilNo); break;
            case 8: deney8_IsiticiSuresi(malzemeler, c, girdi, muhendisAdi, sicilNo); break;
            case 9: deney9_IsilDenge(malzemeler, c, girdi, muhendisAdi, sicilNo); break;
            case 0:
                printf("\n==================================================\n");
                printf("OTURUM SONLANDIRILDI\n");
                printf("Muhendis             : %s (Sicil: %s)\n", muhendisAdi, sicilNo);
                printf("Yapilan Deney Sayisi : %d\n", yapilanDeneySayisi);
                printf("==================================================\n");
                break;
        }
    } while (secim != 0);

    return 0;
}