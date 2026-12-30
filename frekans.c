/*
 * Harf Frekansi Programi
 * Kullanicinin girdigi dosyadaki Turk alfabesine ait 29 harfin kac kez
 * gectigini sayar (buyuk/kucuk harf ayrimi yapmaz) ve sonucu
 * frekans.txt'ye yazar.
 */
#include <stdio.h>
#include <string.h>

#define HARF_SAYISI 29
#define AD_UZUNLUGU 260

/* Her harfin buyuk, kucuk halini ve kac kez gectigini tutar.
   Turkce harfler UTF-8'de 2 bayt yer kapladigi icin (+1 '\0') dizi boyutu 3'tur. */
typedef struct {
    char buyuk[3];
    char kucuk[3];
    int frekans;
} Harf;

/* Dosyadan bir UTF-8 karakter okuyup "karakter" dizisine yazar.
   Karakter okunduysa 1, dosya sonuna gelindiyse 0 dondurur. */
int karakterOku(FILE *dosya, char karakter[5]) {
    int c = fgetc(dosya);
    if (c == EOF) {
        return 0;
    }

    /* Ilk bayta bakarak arkasindan kac bayt daha okunacagini bul */
    int kalanBayt = 0;
    if (c >= 0xF0)      kalanBayt = 3;
    else if (c >= 0xE0) kalanBayt = 2;
    else if (c >= 0xC0) kalanBayt = 1;

    karakter[0] = (char)c;
    int i = 1;

    /* Karakterin geri kalan baytlarini diziye ekle */
    while (kalanBayt > 0) {
        c = fgetc(dosya);
        if (c == EOF) break;
        karakter[i++] = (char)c;
        kalanBayt--;
    }
    karakter[i] = '\0'; /* diziyi sonlandir */

    return 1;
}

int main(void) {
    /* Turkce harfler UTF-8 bayt degerleriyle tanimlandi;
       boylece isletim sistemi ve editor kodlamasindan etkilenmez. */
    Harf harfler[HARF_SAYISI] = {
        {"A", "a", 0}, {"B", "b", 0}, {"C", "c", 0},
        {"\xC3\x87", "\xC3\xA7", 0}, /* C, c (cengelli) */
        {"D", "d", 0}, {"E", "e", 0}, {"F", "f", 0}, {"G", "g", 0},
        {"\xC4\x9E", "\xC4\x9F", 0}, /* G, g (yumusak) */
        {"H", "h", 0},
        {"I", "\xC4\xB1", 0},        /* I, i (noktasiz) */
        {"\xC4\xB0", "i", 0},        /* I, i (noktali) */
        {"J", "j", 0}, {"K", "k", 0}, {"L", "l", 0}, {"M", "m", 0},
        {"N", "n", 0}, {"O", "o", 0},
        {"\xC3\x96", "\xC3\xB6", 0}, /* O, o (noktali) */
        {"P", "p", 0}, {"R", "r", 0}, {"S", "s", 0},
        {"\xC5\x9E", "\xC5\x9F", 0}, /* S, s (cengelli) */
        {"T", "t", 0}, {"U", "u", 0},
        {"\xC3\x9C", "\xC3\xBC", 0}, /* U, u (noktali) */
        {"V", "v", 0}, {"Y", "y", 0}, {"Z", "z", 0}
    };

    /* Kullanicidan dosya adini al (bosluklu dosya adlari icin fgets kullanildi) */
    char dosyaAdi[AD_UZUNLUGU];
    printf("Dosya adini giriniz: ");
    if (fgets(dosyaAdi, sizeof(dosyaAdi), stdin) == NULL) {
        printf("Dosya adi okunamadi.\n");
        return 1;
    }

    /* fgets'in sona ekledigi satir sonu (\n veya \r) karakterini temizle */
    for (int i = 0; dosyaAdi[i] != '\0'; i++) {
        if (dosyaAdi[i] == '\n' || dosyaAdi[i] == '\r') {
            dosyaAdi[i] = '\0';
            break;
        }
    }

    /* Girdi dosyasini okuma modunda ac ve kontrol et */
    FILE *dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        printf("Dosya acilamadi.\n");
        return 1;
    }

    /* Dosyadan tek tek karakter okuyup eslesen harfin sayacini artir */
    char karakter[5];
    while (karakterOku(dosya, karakter)) {
        for (int i = 0; i < HARF_SAYISI; i++) {
            if (strcmp(karakter, harfler[i].buyuk) == 0 ||
                strcmp(karakter, harfler[i].kucuk) == 0) {
                harfler[i].frekans++;
                break; /* harf bulundu, donguyu sonlandir */
            }
        }
    }
    fclose(dosya);

    /* Sonuclari yazmak icin frekans.txt dosyasini olustur */
    FILE *sonuc = fopen("frekans.txt", "w");
    if (sonuc == NULL) {
        printf("frekans.txt olusturulamadi.\n");
        return 1;
    }

    /* Her harfi ve frekansini dosyaya yaz */
    for (int i = 0; i < HARF_SAYISI; i++) {
        fprintf(sonuc, "%s %d\n", harfler[i].buyuk, harfler[i].frekans);
    }
    fclose(sonuc);

    printf("frekans.txt dosyasi olusturuldu.\n");
    return 0;
}