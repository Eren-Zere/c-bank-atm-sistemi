#include <stdio.h>
#include <stdlib.h>
#include "banka.h"

void kullanici_menusu(Hesap *aktif_hesap) {
    int secim;
    do {
        printf("\n--- HESAP MENUSU ---\n");
        printf("1. Bakiye Sorgula\n");
        printf("2. Para Yatir\n");
        printf("3. Para Cek\n");
        printf("4. Havale / EFT\n");
        printf("5. Cikis Yap\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                printf("Guncel Bakiyeniz: %.2f TL\n", aktif_hesap->bakiye);
                break;
            case 2:
                para_yatir(aktif_hesap);
                break;
            case 3:
                para_cek(aktif_hesap);
                break;
            case 4:
                havale_yap(aktif_hesap);
                break;
            case 5:
                printf("Guvenli cikis yapildi. Iyi gunler!\n");
                break;
            default:
                printf("Gecersiz secim. Lutfen tekrar deneyin.\n");
        }
    } while (secim != 5);
}

int main() {
    int ana_secim;
    Hesap aktif_hesap; // Sisteme giren kullanıcının bilgilerini burada tutacağız

    do {
        printf("\n=== C-BANK ATM SISTEMI ===\n");
        printf("1. Giris Yap\n");
        printf("2. Yeni Hesap Olustur\n");
        printf("3. Sistemi Kapat\n");
        printf("Seciminiz: ");
        scanf("%d", &ana_secim);

        switch (ana_secim) {
            case 1:
                if (giris_yap(&aktif_hesap)) {
                    kullanici_menusu(&aktif_hesap);
                }
                break;
            case 2:
                yeni_hesap_olustur();
                break;
            case 3:
                printf("Sistem kapatiliyor...\n");
                break;
            default:
                printf("Gecersiz secim!\n");
        }
    } while (ana_secim != 3);

    return 0;
}
