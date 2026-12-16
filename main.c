#include <stdio.h>
#include <stdlib.h>

#define c_su 4186.0

// En buyuk ve en kucuk sonucu bulan ortak fonksiyon
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    *maxIndis = 0;
    *minIndis = 0;

    for (int i = 1; i < n; i++) //koseli parantez yasak oldugu icin pointer kullandim
    {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
        {
            *maxIndis = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *minIndis))
        {
            *minIndis = i;
        }
    }
}

// Deney sonuclarini ekrana yazdiran ortak fonksiyon
void sonuclariYazdir(const char **malzemeler, const double *sonuclar, const char *birim)
{
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    for (int i = 0; i < 8; i++)
    {
        printf("%-10s : %.2f %s\n", *(malzemeler + i), *(sonuclar + i), birim);
    }

    printf("En yuksek  : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk   : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

// 1. Isi Miktari Deneyi
void isiMiktari(const char **malzemeler, const double *ozgul_isi, double *m, double *dT)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = (*m) * (*(ozgul_isi + i)) * (*dT);
    }

    printf("\nDeney 1: Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    sonuclariYazdir(malzemeler, sonuclar, "J");

    //Sicaklik degisiminin isaretine göre isi alisverisi.
    if (*dT < 0)
    {
        printf("Sicaklik dustugu icin cisim isi verir.\n");
    }
    else if (*dT > 0)
    {
        printf("Sicaklik arttigi icin cisim isi alir.\n");
    }
    else
    {
        printf("Sicaklik degismedigi icin herhangi bir isi alisverisi olmaz.\n");
    }

    free(sonuclar);
}

// 2. Sicaklik Degisimi Deneyi
void sicaklikDegisimi(const char **malzemeler, const double *ozgul_isi, double *Q, double *m)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = (*Q) / ((*m) * (*(ozgul_isi + i)));
    }

    printf("\nDeney 2: Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    sonuclariYazdir(malzemeler, sonuclar, "C");
    printf("Ozgul isisi en dusuk olan Kursun'dur ve en cok sicaklik degisimi Kursunda gozlemlenir.\n");

    free(sonuclar);
}

// 3. Kutle Olcum Deneyi
void kutleOlcumu(const char **malzemeler, const double *ozkutle, double *V)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = (*(ozkutle + i)) * (*V);
    }

    printf("\nDeney 3: Kutle Olcumu (V = %.2f m3)\n", *V);
    sonuclariYazdir(malzemeler, sonuclar, "kg");
    printf("Ayni hacimde en agir Altin, en hafif Cam'dir.\n");

    free(sonuclar);
}

// 4. Isi Sigasi Deneyi
void isiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgul_isi, double *V)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        double kutle = (*(ozkutle + i)) * (*V);
        *(sonuclar + i) = kutle * (*(ozgul_isi + i));
    }

    printf("\nDeney 4: Isi Sigasi (V = %.2f m3)\n", *V);
    sonuclariYazdir(malzemeler, sonuclar, "J/K");
    printf("Sicakligi 1 K artirmak icin en fazla isi Bakir'a verilmelidir.\n");

    free(sonuclar);
}

// 5. Boyca Uzama Deneyi
void boycaUzama(const char **malzemeler, const double *uzama_katsayisi, double *L0, double *dT)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    int maxIndis, minIndis;

    for (int i = 0; i < 8; i++)
    {
        double dL_metre = (*L0) * (*(uzama_katsayisi + i)) * (*dT);
        *(sonuclar + i) = dL_metre * 1000.0; // En düsük yüksek karsilastirmasi, mm'ye cevirme
    }

    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("\nDeney 5: Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *dT);

    for (int i = 0; i < 8; i++)
    {
        double L_son = (*L0) + (*(sonuclar + i) / 1000.0);
        printf("%-10s : dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L_son);
    }

    printf("En yuksek  : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Uzama katsayisi buyuk olan Kursun'dur.\n");

    free(sonuclar);
}

// 6. Hacimce Genlesme Deneyi
void hacimceGenlesme(const char **malzemeler, const double *uzama_katsayisi, double *V0, double *dT)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        double dV_m3 = (*V0) * (3.0 * (*(uzama_katsayisi + i))) * (*dT);
        *(sonuclar + i) = dV_m3 * 1000000.0; // m3 -> cm3 cevirme
    }

    printf("\nDeney 6: Hacimce Genlesme (V0 = %.2f m3, dT = %.2f C)\n", *V0, *dT);
    sonuclariYazdir(malzemeler, sonuclar, "cm3");
    printf("Hacimce genlesme katsayisi yaklasik olarak 3 alfa alinir.\n");

    free(sonuclar);
}

// 7. Isi Iletimi Deneyi
void isiIletimi(const char **malzemeler, const double *isi_iletkenligi, double *A, double *d, double *T1, double *T2)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = ((*(isi_iletkenligi + i)) * (*A) * ((*T1) - (*T2))) / (*d);
    }

    printf("\nDeney 7: Isi Iletimi (A = %.2f m2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)\n", *A, *d, *T1, *T2);
    sonuclariYazdir(malzemeler, sonuclar, "W");
    printf("Gumus isiyi en hizli iletir(en iyi iletkendir), Cam iyi bir yalitkandir.\n");

    free(sonuclar);
}

// 8. Isitici Suresi Deneyi
void isiticiSuresi(const char **malzemeler, const double *ozgul_isi, double *m, double *dT, double *P)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    int maxIndis, minIndis;

    for (int i = 0; i < 8; i++)
    {
        *(sonuclar + i) = ((*m) * (*(ozgul_isi + i)) * (*dT)) / (*P);
    }

    enBuyukEnKucuk(sonuclar, 8, &maxIndis, &minIndis);

    printf("\nDeney 8: Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", *m, *dT, *P);

    for (int i = 0; i < 8; i++)
    {
        int toplam_sn = (int)(*(sonuclar + i));
        int dk = toplam_sn / 60;
        int sn = toplam_sn % 60;
        printf("%-10s : %.2f s (%d dk : %d sn)\n", *(malzemeler + i), *(sonuclar + i), dk, sn);
    }

    printf("En yuksek  : %s (%.2f s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Ozgul isisi yuksek olan Aluminyum en gec isinir.\n");

    free(sonuclar);
}

// 9. Isil Denge (Kalorimetre) Deneyi
void isilDenge(const char **malzemeler, const double *ozgul_isi, double *m1, double *T1, double *m2, double *T2)
{
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < 8; i++)
    {
        double pay = ((*m1) * (*(ozgul_isi + i)) * (*T1)) + ((*m2) * c_su * (*T2));
        double payda = ((*m1) * (*(ozgul_isi + i))) + ((*m2) * c_su);
        *(sonuclar + i) = pay / payda;
    }

    printf("\nDeney 9: Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", *m1, *T1, *m2, *T2);
    sonuclariYazdir(malzemeler, sonuclar, "C");

    //Ilk sicakliklara gore isi akis yonu belirlenir.
    if (*T1 > *T2)
    {
        printf("Malzeme isi verir, su isi alir. \n");
    }
    else if (*T1 < *T2)
    {
        printf("Su isi verir, malzeme isi alir. \n");
    }
    else
    {
        printf("Isi alisverisi gerceklesmez. \n");
    }

    free(sonuclar);
}

int main()
{
    char muhendis[50];
    int sicilno, secim;
    int deney_sayisi = 0;

    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    double ozgul_isi[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double boyca_uzama_katsayisi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isi_iletkenligi[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

    double m, m1, m2, dT, Q, V, V0, L0, A, d, T1, T2, P;

    printf("Muhendis Adi Soyadi: ");
    scanf("%49[^\n]", muhendis);

    printf("Laboratuvar Sicil No: ");
    scanf("%d", &sicilno);

    do
    {
        printf("\n========== DENEY TUTANAGI ==========\n");
        printf("Muhendis: %s | Sicil No: %d\n", muhendis, sicilno);
        printf("\n1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        switch (secim)
        {
            case 1:
                printf("Kutle (m, kg): ");
                scanf("%lf", &m);
                m = (m < 0) ? -m : m; // Ternary ile mutlak deger

                printf("Sicaklik degisimi (dT, C): ");
                scanf("%lf", &dT);

                isiMiktari(malzemeler, ozgul_isi, &m, &dT);
                deney_sayisi++;
                break;

            case 2:
                printf("Verilen isi (Q, J): ");
                scanf("%lf", &Q);

                do
                {
                    printf("Kutle (m, kg): ");
                    scanf("%lf", &m);
                    m = (m < 0) ? -m : m;  //ternary ile negatif girisi pozitife cevirir.

                    if (m == 0)
                    {
                        printf("Kutle 0 olamaz tekrar giriniz!\n");
                    }
                } while (m == 0);

                sicaklikDegisimi(malzemeler, ozgul_isi, &Q, &m);
                deney_sayisi++;
                break;

            case 3:
                printf("Hacim (V, m3): ");
                scanf("%lf", &V);
                V = (V < 0) ? -V : V;

                kutleOlcumu(malzemeler, ozkutle, &V);
                deney_sayisi++;
                break;

            case 4:
                printf("Hacim (V, m3): ");
                scanf("%lf", &V);
                V = (V < 0) ? -V : V;

                isiSigasi(malzemeler, ozkutle, ozgul_isi, &V);
                deney_sayisi++;
                break;

            case 5:
                printf("Ilk boy (L0, m): ");
                scanf("%lf", &L0);
                L0 = (L0 < 0) ? -L0 : L0;

                printf("Sicaklik degisimi (dT, C): ");
                scanf("%lf", &dT);

                boycaUzama(malzemeler, boyca_uzama_katsayisi, &L0, &dT);
                deney_sayisi++;
                break;

            case 6:
                printf("Ilk hacim (V0, m3): ");
                scanf("%lf", &V0);
                V0 = (V0 < 0) ? -V0 : V0;

                printf("Sicaklik degisimi (dT, C): ");
                scanf("%lf", &dT);

                hacimceGenlesme(malzemeler, boyca_uzama_katsayisi, &V0, &dT);
                deney_sayisi++;
                break;

            case 7:
                printf("Yuzey alani (A, m2): ");
                scanf("%lf", &A);
                A = (A < 0) ? -A : A;

                do
                {
                    printf("Kalinlik (d, m): ");
                    scanf("%lf", &d);
                    d = (d < 0) ? -d : d;

                    if (d == 0)
                    {
                        printf("Kalinlik 0 olamaz tekrar giriniz!\n");
                    }
                } while (d == 0);

                printf("Sicak taraf sicakligi (T1, C): ");
                scanf("%lf", &T1);

                printf("Soguk taraf sicakligi (T2, C): ");
                scanf("%lf", &T2);

                isiIletimi(malzemeler, isi_iletkenligi, &A, &d, &T1, &T2);
                deney_sayisi++;
                break;

            case 8:
                printf("Kutle (m, kg): ");
                scanf("%lf", &m);
                m = (m < 0) ? -m : m;

                do
                {
                    printf("Sicaklik artisi (dT, C): ");
                    scanf("%lf", &dT);

                    if (dT < 0)
                    {
                        printf("Isitici sogutma yapamaz, dT negatif olamaz. Tekrar giriniz!\n");
                    }
                } while (dT < 0);

                do
                {
                    printf("Isitici gucu (P, W): ");
                    scanf("%lf", &P);
                    P = (P < 0) ? -P : P;

                    if (P == 0)
                    {
                        printf("Guc 0 olamaz, tekrar giriniz!\n");
                    }
                } while (P == 0);

                isiticiSuresi(malzemeler, ozgul_isi, &m, &dT, &P);
                deney_sayisi++;
                break;

            case 9:
                do
                {
                    printf("Malzeme kutlesi (m1, kg): ");
                    scanf("%lf", &m1);
                    m1 = (m1 < 0) ? -m1 : m1;

                    printf("Su kutlesi (m2, kg): ");
                    scanf("%lf", &m2);
                    m2 = (m2 < 0) ? -m2 : m2;

                    if (m1 == 0 && m2 == 0)
                    {
                        printf("m1 ve m2 ayni anda 0 olamaz, tekrar giriniz!\n");
                    }
                } while (m1 == 0 && m2 == 0);

                printf("Malzeme sicakligi (T1, C): ");
                scanf("%lf", &T1);

                printf("Su sicakligi (T2, C): ");
                scanf("%lf", &T2);

                isilDenge(malzemeler, ozgul_isi, &m1, &T1, &m2, &T2);
                deney_sayisi++;
                break;

            case 0:
                printf("\nOturum Ozeti: Toplam %d deney yapildi. Program kapatiliyor.\n", deney_sayisi);
                break;

            default:
                printf("Uyari: Gecersiz secim lutfen 0 ile 9 arasinda bir sayi giriniz!\n");
                break;
        }

    } while (secim != 0);

    return 0;
}
