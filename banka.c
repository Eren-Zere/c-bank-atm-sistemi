#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banka.h"


#define DOSYA_ADI "banka_verileri.dat"

void tamponu_temizle() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void yeni_hesap_olustur() {
    Hesap yeni_hesap;
    FILE *dosya = fopen(DOSYA_ADI, "ab"); // Ekleme (append binary) modunda aç

    if (dosya == NULL) {
        printf("Hata: Veri dosyasi acilamadi!\n");
        return;
    }

    printf("\n--- YENI HESAP OLUSTUR ---\n");
    printf("Hesap Numarasi belirleyin (Orn: 1001): ");
    scanf("%d", &yeni_hesap.hesap_no);
    tamponu_temizle();

    printf("Isim Soyisim: ");
    fgets(yeni_hesap.isim, sizeof(yeni_hesap.isim), stdin);
    yeni_hesap.isim[strcspn(yeni_hesap.isim, "\n")] = 0; // Sondaki '\n' karakterini sil

    printf("Sifre belirleyin: ");
    scanf("%19s", yeni_hesap.sifre);
    tamponu_temizle();

    yeni_hesap.bakiye = 0.0;

    fwrite(&yeni_hesap, sizeof(Hesap), 1, dosya);
    fclose(dosya);
    printf("Hesabiniz basariyla olusturuldu!\n");
}

int giris_yap(Hesap *aktif_hesap) {
    int girilen_hesap_no;
    char girilen_sifre[20];
    FILE *dosya = fopen(DOSYA_ADI, "rb"); // Okuma (read binary) modunda aç
    Hesap gecici_hesap;
    int bulundu = 0;

    if (dosya == NULL) {
        printf("Kayitli kullanici bulunamadi. Lutfen once hesap olusturun.\n");
        return 0;
    }

    printf("\n--- GIRIS YAP ---\n");
    printf("Hesap Numarasi: ");
    scanf("%d", &girilen_hesap_no);
    tamponu_temizle();

    printf("Sifre: ");
    scanf("%19s", girilen_sifre);
    tamponu_temizle();

    // Dosyadaki kayitlari tek tek oku ve karsilastir
    while (fread(&gecici_hesap, sizeof(Hesap), 1, dosya)) {
        if (gecici_hesap.hesap_no == girilen_hesap_no && strcmp(gecici_hesap.sifre, girilen_sifre) == 0) {
            *aktif_hesap = gecici_hesap; // Bilgileri ana programa aktar
            bulundu = 1;
            break;
        }
    }

    fclose(dosya);

    if (bulundu) {
        printf("Giris basarili. Hos geldiniz, %s!\n", aktif_hesap->isim);
        return 1;
    } else {
        printf("Hata: Hesap numarasi veya sifre yanlis.\n");
        return 0;
    }
}

void bakiye_guncelle(Hesap *hesap) {
    FILE *dosya = fopen(DOSYA_ADI, "rb+"); // Okuma ve yazma modunda aç
    Hesap okunan;

    if (dosya == NULL) {
        printf("Hata: Veri dosyasi acilamadi!\n");
        return;
    }

    while (fread(&okunan, sizeof(Hesap), 1, dosya)) {
        if (okunan.hesap_no == hesap->hesap_no) {
            // İmleci bir 'Hesap' boyutu kadar geri al ve güncel veriyi üzerine yaz
            fseek(dosya, -(long)sizeof(Hesap), SEEK_CUR);
            fwrite(hesap, sizeof(Hesap), 1, dosya);
            break;
        }
    }
    fclose(dosya);
}

void para_cek(Hesap *hesap) {
    double miktar;
    printf("Cekmek istediginiz tutar: ");
    scanf("%lf", &miktar);

    if (miktar > 0 && miktar <= hesap->bakiye) {
        hesap->bakiye -= miktar;
        bakiye_guncelle(hesap);
        printf("%.2f TL cekildi. Yeni bakiye: %.2f TL\n", miktar, hesap->bakiye);
    } else {
        printf("Hata: Yetersiz bakiye veya gecersiz tutar.\n");
    }
}

void para_yatir(Hesap *hesap) {
    double miktar;
    printf("Yatirmak istediginiz tutar: ");
    scanf("%lf", &miktar);

    if (miktar > 0) {
        hesap->bakiye += miktar;
        bakiye_guncelle(hesap);
        printf("%.2f TL yatirildi. Yeni bakiye: %.2f TL\n", miktar, hesap->bakiye);
    } else {
        printf("Hata: Gecersiz tutar.\n");
    }
}

void havale_yap(Hesap *gonderen_hesap) {
    int alici_hesap_no;
    double miktar;
    FILE *dosya = fopen(DOSYA_ADI, "rb+");
    Hesap alici_hesap;
    int alici_bulundu = 0;

    printf("Havale yapilacak Hesap Numarasi: ");
    scanf("%d", &alici_hesap_no);
    printf("Gonderilecek tutar: ");
    scanf("%lf", &miktar);

    if (dosya == NULL) {
        printf("Hata: Veri dosyasi acilamadi!\n");
        return;
    }

    if (alici_hesap_no == gonderen_hesap->hesap_no) {
        printf("Hata: Kendi hesabiniza havale yapamazsiniz.\n");
        fclose(dosya);
        return;
    }

    if (miktar <= 0 || miktar > gonderen_hesap->bakiye) {
        printf("Hata: Yetersiz bakiye veya gecersiz tutar.\n");
        fclose(dosya);
        return;
    }

    // Alıcıyı dosyada ara
    while (fread(&alici_hesap, sizeof(Hesap), 1, dosya)) {
        if (alici_hesap.hesap_no == alici_hesap_no) {
            alici_bulundu = 1;
            // Alıcının bakiyesini artır ve dosyaya geri yaz
            alici_hesap.bakiye += miktar;
            fseek(dosya, -(long)sizeof(Hesap), SEEK_CUR);
            fwrite(&alici_hesap, sizeof(Hesap), 1, dosya);
            break;
        }
    }
    fclose(dosya);

    if (alici_bulundu) {
        // Gönderenin bakiyesini düş ve dosyayı güncelle
        gonderen_hesap->bakiye -= miktar;
        bakiye_guncelle(gonderen_hesap);
        printf("Islem basarili! %d nolu hesaba %.2f TL gonderildi.\n", alici_hesap_no, miktar);
        printf("Kalan bakiyeniz: %.2f TL\n", gonderen_hesap->bakiye);
    } else {
        printf("Hata: %d numarali alici hesabi bulunamadi.\n", alici_hesap_no);
    }
}
