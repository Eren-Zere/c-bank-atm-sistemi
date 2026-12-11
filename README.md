# C-Bank ATM Sistemi

C dilinde yazılmış, konsolda çalışan bir banka/ATM uygulaması. Kullanıcılar hesap açabilir, hesap numarası ve şifreyle giriş yapabilir, para yatırıp çekebilir ve başka bir hesaba havale gönderebilir.

Tüm hesaplar **ikili (binary) bir dosyada** saklanır. Program kapatılıp yeniden açıldığında hesaplar ve bakiyeler kaybolmaz.

## Özellikler

- Yeni hesap oluşturma (hesap no, ad soyad, şifre)
- Hesap numarası ve şifre ile giriş
- Bakiye sorgulama
- Para yatırma ve para çekme (yetersiz bakiye ve geçersiz tutar kontrolü ile)
- Başka bir hesaba havale / EFT
- Verilerin `banka_verileri.dat` dosyasında kalıcı olarak saklanması

## Kullanılan C Konuları

| Konu | Projede kullanıldığı yer |
|---|---|
| `typedef struct` | `Hesap` veri yapısı |
| Başlık dosyası (`.h`) ve çok dosyalı proje | `banka.h`, `banka.c`, `main.c` |
| İkili dosya işlemleri | `fopen` (`ab`, `rb`, `rb+`), `fread`, `fwrite` |
| Dosyada konum değiştirme | `fseek` ile kaydın üzerine yazarak bakiye güncelleme |
| Pointer ile fonksiyona veri aktarma | `Hesap *aktif_hesap` |
| Güvenli metin okuma | `fgets` + `strcspn` ile satır sonu temizleme |

## Proje Yapısı

```
c-bank-atm-sistemi/
├── banka.h    # Hesap yapısı ve fonksiyon prototipleri
├── banka.c    # Hesap, giriş, para yatırma/çekme ve havale işlemleri
└── main.c     # Ana menü ve kullanıcı menüsü
```

## Nasıl Çalıştırılır

**GCC ile:**

```bash
gcc main.c banka.c -o banka
./banka
```

**Dev-C++ ile:** Yeni bir *Console Application* projesi oluşturun, `main.c`, `banka.c` ve `banka.h` dosyalarını projeye ekleyin ve **F11** ile derleyip çalıştırın.

## Örnek Kullanım

```
=== C-BANK ATM SISTEMI ===
1. Giris Yap
2. Yeni Hesap Olustur
3. Sistemi Kapat
Seciminiz: 1

--- GIRIS YAP ---
Hesap Numarasi: 1001
Sifre: sifre1
Giris basarili. Hos geldiniz, Ali Yilmaz!

--- HESAP MENUSU ---
Seciminiz: 2
Yatirmak istediginiz tutar: 500
500.00 TL yatirildi. Yeni bakiye: 500.00 TL

Seciminiz: 4
Havale yapilacak Hesap Numarasi: 1002
Gonderilecek tutar: 200
Islem basarili! 1002 nolu hesaba 200.00 TL gonderildi.
Kalan bakiyeniz: 300.00 TL
```

## Geliştirme Fikirleri

- Şifrelerin dosyada düz metin yerine **hash** olarak saklanması
- Aynı hesap numarasıyla ikinci bir hesap açılmasının engellenmesi
- Hatalı şifre denemelerinde hesabın geçici olarak kilitlenmesi
- İşlem geçmişinin (hesap ekstresi) tutulması

> Bu proje eğitim amaçlıdır; gerçek bankacılık verisiyle kullanılmamalıdır.

## Geliştirici

**Eren Zere** · Bilgisayar Mühendisliği, Bilecik Şeyh Edebali Üniversitesi
