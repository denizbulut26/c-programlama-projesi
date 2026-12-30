/*
   devam.txt dosyasındaki her satırın biçimi:
  <numara> <SOYAD> <AD> <devamsızlık>      örnek: 26181628426 BALOĞLU TANEM 7
 */

#include <stdio.h>

/* Programda kullanılan sabit değerler */
#define N      27   /* Sınıf mevcudu, yani dizinin eleman sayısı               */
#define NO_UZ  12   /* Numara dizgisinin uzunluğu (11 hane + '\0')             */
#define AD_UZ  30   /* Ad ve soyad dizgilerinin uzunluğu                       */

/*
  a) Bir öğrencinin bilgilerini bir arada tutan yapı.
     Numara üzerinde hesap yapılmayacağı için dizgi olarak tutulur.
 */
struct ogrenci {
    char no[NO_UZ];      /* Öğrenci numarası   */
    char ad[AD_UZ];      /* Öğrencinin adı     */
    char soyad[AD_UZ];   /* Öğrencinin soyadı  */
    int  devamsizlik;    /* Devamsızlık sayısı */
};
/*
 * a) ekle fonksiyonu
   dosyaAdi ile verilen dosyayı satır satır okur ve her satırdaki öğrenciyi
   dizinin sıradaki elemanına yerleştirir.

   dizi     : Doldurulacak dizinin başlangıç adresi
   dosyaAdi : Okunacak dosyanın adı
   Dönüş    : Okunan kayıt sayısı (dosya açılamazsa 0)
 */
int ekle(struct ogrenci *dizi, char *dosyaAdi)
{
    FILE *dosya;   /* Dosya göstergesi                         */
    int i = 0;     /* Okunan kayıt sayısı / sıradaki dizi hücresi */

    /* Dosyayı okuma ("r") modunda aç */
    dosya = fopen(dosyaAdi, "r");

    /* Dosya açılamazsa fopen NULL döndürür */
    if (dosya == NULL) {
        printf("%s dosyasi acilamadi!\n", dosyaAdi);
        return 0;
    }

    /*
      Dizi dolmadığı (i < N) ve satırdaki 4 bilgi de okunabildiği sürece
      okumaya devam et. fscanf kaç değer okuduğunu döndürür; dosya
      bittiğinde 4 döndürmez ve döngü sona erer.

      (dizi + i) dizinin i. elemanının adresidir, -> ile o elemanın
      alanlarına erişilir. Dosyada önce soyad sonra ad geldiği için okuma
      da bu sırayla yapılır. Dizgilerin önüne & konmaz çünkü dizi adı zaten
      bir adrestir; tamsayı olan devamsızlık için & gerekir.
     */
    while (i < N && fscanf(dosya, "%s %s %s %d",
                           (dizi + i)->no,
                           (dizi + i)->soyad,
                           (dizi + i)->ad,
                           &(dizi + i)->devamsizlik) == 4) {
        i++;   /* Bir sonraki hücreye geç */
    }

    fclose(dosya);   /* Dosyayı kapat */
    return i;        /* Okunan kayıt sayısını döndür */
}


/*
 * b) sirala fonksiyonu
   Diziyi devamsızlık değerine göre büyükten küçüğe (azalan) sıralar.
   Bubble Sort (kabarcık sıralaması) kullanılır: yan yana iki öğrenci
   karşılaştırılır, soldakinin devamsızlığı sağdakinden küçükse yerleri
   değiştirilir. Her turun sonunda en küçük değer dizinin sonuna yerleşir.

   dizi : Sıralanacak dizinin başlangıç adresi
   n    : Dizideki kayıt sayısı
 */
void sirala(struct ogrenci *dizi, int n)
{
    int i, j;
    struct ogrenci gecici;   /* Yer değiştirmede kullanılan geçici değişken */

    /* n elemanlı dizi için n-1 tur yapılır */
    for (i = 0; i < n - 1; i++) {

        /* Sondaki i eleman önceki turlarda yerine oturdu, onlara bakılmaz */
        for (j = 0; j < n - 1 - i; j++) {

            /* Soldaki küçükse sıra yanlıştır: iki öğrencinin yerini değiştir.
               Struct'ın tamamı taşındığı için no, ad, soyad ve devamsızlık
               birlikte yer değiştirir. */
            if (dizi[j].devamsizlik < dizi[j + 1].devamsizlik) {
                gecici      = dizi[j];
                dizi[j]     = dizi[j + 1];
                dizi[j + 1] = gecici;
            }
        }
    }
}


/*
  c) yazdir fonksiyonu
   Dizideki kayıtları devam.txt ile aynı biçimde dosyaya yazar.

   dizi     : Yazılacak dizinin başlangıç adresi
   n        : Kayıt sayısı
   dosyaAdi : Oluşturulacak dosyanın adı
 */
void yazdir(struct ogrenci *dizi, int n, char *dosyaAdi)
{
    FILE *dosya;
    int i;

    /* Dosyayı yazma ("w") modunda aç; yoksa oluşturulur, varsa içi silinir */
    dosya = fopen(dosyaAdi, "w");

    if (dosya == NULL) {
        printf("%s dosyasi olusturulamadi!\n", dosyaAdi);
        return;
    }

    /* Her öğrenciyi bir satır olarak dosyaya yaz */
    for (i = 0; i < n; i++) {
        fprintf(dosya, "%s %s %s %d\n",
                (dizi + i)->no, (dizi + i)->soyad,
                (dizi + i)->ad, (dizi + i)->devamsizlik);
    }

    fclose(dosya);   /* Dosyayı kapat */
}


int main(void)
{
    struct ogrenci ogrenciler[N];   /* 27 elemanlı öğrenci dizisi        */
    int adet;                       /* Dosyadan okunan kayıt sayısı      */

    /* 1) devam.txt dosyasındaki kayıtları diziye aktar */
    adet = ekle(ogrenciler, "devam.txt");

    /* Hiç kayıt okunamadıysa programı sonlandır */
    if (adet == 0) {
        printf("devam.txt dosyasindan kayit okunamadi!\n");
        return 1;
    }

    /* 2) Diziyi devamsızlığa göre büyükten küçüğe sırala */
    sirala(ogrenciler, adet);

    /* 3) Sıralı diziyi toplam.txt dosyasına yaz */
    yazdir(ogrenciler, adet, "toplam.txt");

    printf("Sirali liste toplam.txt dosyasina yazildi.\n");
    return 0;
}
