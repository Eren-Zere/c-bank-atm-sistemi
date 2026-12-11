#ifndef BANKA_H
#define BANKA_H

// Kullanıcı bilgilerini tutacak yapı
typedef struct {
    int hesap_no;
    char sifre[20];
    char isim[50];
    double bakiye;
} Hesap;

// Fonksiyon Prototipleri
void yeni_hesap_olustur();
int giris_yap(Hesap *aktif_hesap);
void bakiye_guncelle(Hesap *hesap);
void para_cek(Hesap *hesap);
void para_yatir(Hesap *hesap);
void havale_yap(Hesap *gonderen_hesap);
void tamponu_temizle(); // scanf sonrası '\n' karakterini temizlemek için

#endif
