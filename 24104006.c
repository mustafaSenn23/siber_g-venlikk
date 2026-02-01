#include <stdio.h>
#include <string.h>
#include <ctype.h>

/**
 * deşifreEt: Bulunan anahtarı kullanarak metni orijinal haline döndürür.
 * Parametreler: metin (şifreli metin), anahtar (tahmin edilen kaydırma miktarı)
 */
void deşifreEt(char metin[], int anahtar) {
    printf("\nCozulen Metin (Anahtar %d): ", anahtar);
    
    for (int i = 0; metin[i] != '\0'; i++) {
        // Sadece harf olan karakterleri işleme sokuyoruz (noktalama ve boşluklar hariç)
        if (isalpha(metin[i])) {
            char harf = tolower(metin[i]);
            
            /* MODÜLO ARİTMETİĞİ:
               Harften 'a' çıkararak 0-25 arası bir indeks elde ediyoruz.
               Anahtarı çıkarıp 26 eklememizin sebebi, sonucun negatif çıkmasını engellemek.
               % 26 ile alfabenin dışına taşmamasını sağlıyoruz.
            */
            char yeniHarf = ((harf - 'a' - anahtar + 26) % 26) + 'a';
            printf("%c", yeniHarf);
        } else {
            // Harf dışındaki karakterleri (boşluk, nokta vb.) aynen yazdırıyoruz
            printf("%c", metin[i]);
        }
    }
    printf("\n");
}

int main() {
    char sifreliMetin[500];
    int frekans[26] = {0}; // Alfabedeki 26 harf için sayaç kutuları (A=0, B=1...)
    int i, enYuksekFrekans = 0;
    char enSikHarf;

    printf("Sifreli metni giriniz: ");
    fgets(sifreliMetin, sizeof(sifreliMetin), stdin);

    /* ADIM 1: ANALİZ (FREKANS SAYIMI)
       Metindeki her bir harfi tek tek geziyor ve alfabedeki karşılığını 1 artırıyoruz.
    */
    for (i = 0; sifreliMetin[i] != '\0'; i++) {
        if (isalpha(sifreliMetin[i])) {
            // ASCII kodunu kullanarak harfi 0-25 arası bir indekse çeviriyoruz
            int indeks = tolower(sifreliMetin[i]) - 'a';
            frekans[indeks]++; // İlgili harfin sayacını artır
            
            // O ana kadarki en çok tekrar eden harfi güncelliyoruz
            if (frekans[indeks] > enYuksekFrekans) {
                enYuksekFrekans = frekans[indeks];
                enSikHarf = tolower(sifreliMetin[i]);
            }
        }
    }

    /* ADIM 2: İSTATİSTİKSEL TAHMİN
       İngilizcede en sık kullanılan harf 'e'dir. 
       Metnimizde en çok geçen harfin 'e' olduğunu varsayarak aradaki farkı (anahtarı) buluyoruz.
    */
    int tahminAnahtar = (enSikHarf - 'e' + 26) % 26;

    printf("\n--- ANALIZ SONUCU ---");
    printf("\nMetinde en cok gecen harf: '%c' (%d kez)", enSikHarf, enYuksekFrekans);
    printf("\nTahmin edilen kaydirma (Anahtar): %d", tahminAnahtar);

    /* ADIM 3: ÇÖZÜM */
    deşifreEt(sifreliMetin, tahminAnahtar);

    return 0;
}