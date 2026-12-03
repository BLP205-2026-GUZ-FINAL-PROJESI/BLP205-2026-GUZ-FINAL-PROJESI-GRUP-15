#include "modul3.h"     // Bu dosyanin baslik dosyasi (siralama/arama bildirimleri)
#include "modul1.h"     // katalogDiziyeAktar(): bagli listeyi diziye cevirmek icin
#include <iostream>     // cout / endl
#include <iomanip>      // setw, left, right: tablo hizalama
#include <utility>      // swap(): iki elemanin yerini degistirmek icin

using namespace std;

// ---------------------------------------------------------------------------
// diziKitapListele: Dizideki kitaplari baslikli tablo olarak yazdirir.
// const KitapBilgi dizi[]: dizi sadece okunur, bu fonksiyonda degistirilmez.
// ---------------------------------------------------------------------------
void diziKitapListele(const KitapBilgi dizi[], int n, const string& baslik) {
    cout << "\n--- " << baslik << " ---" << endl;      // Tablonun basligi
    cout << left << setw(8) << "ID"
         << setw(34) << "Kitap Adi"
         << setw(24) << "Yazar Adi"
         << right << setw(8) << "Sayfa" << endl;
    cout << string(74, '-') << endl;
    for (int i = 0; i < n; i++) {                       // Dizinin her elemanini sirayla yazdir
        cout << left << setw(8) << dizi[i].kitapID
             << setw(34) << dizi[i].kitapAdi
             << setw(24) << dizi[i].yazarAdi
             << right << setw(8) << dizi[i].sayfaSayisi << endl;
    }
}

// ---------------------------------------------------------------------------
// bubbleSortSayfa: BUBBLE SORT - sayfa sayisina gore kucukten buyuge siralar.
// Komsu iki elemani karsilastirir; sirasizsa yer degistirir (takas). Her turda en
// buyuk eleman sona "kabarcik gibi" cikar.
// Karmasiklik: en kotu/ortalama O(n^2); zaten sirali dizide O(n) (takasYapildi bayragi sayesinde).
// ---------------------------------------------------------------------------
void bubbleSortSayfa(KitapBilgi dizi[], int n, long long& karsilastirma, long long& takas) {
    karsilastirma = 0;                                  // Sayaclari sifirla
    takas = 0;
    for (int i = 0; i < n - 1; i++) {                   // Dis dongu: en fazla n-1 tur
        bool takasYapildi = false;                      // Bu turda hic takas olmazsa dizi siralidir
        for (int j = 0; j < n - i - 1; j++) {           // Ic dongu: sona yerlesen i eleman tekrar karsilastirilmaz
            karsilastirma++;                            // Her komsu karsilastirmasini say
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {   // Soldaki sagdakinden buyukse sira bozuk
                swap(dizi[j], dizi[j + 1]);             // Iki kitabin yerini degistir
                takas++;                                // Takasi say
                takasYapildi = true;                    // Bu turda degisiklik oldu
            }
        }
        if (!takasYapildi) {                            // Hic takas yoksa dizi zaten siralidir
            break;                                      // Erken cikis: gereksiz turlari atla
        }
    }
}

// ---------------------------------------------------------------------------
// insertionSortSayfa: INSERTION SORT - sayfa sayisina gore kucukten buyuge siralar.
// Her elemani, solundaki sirali bolume dogru yere "sokar"; buyuk elemanlar saga kaydirilir.
// Karmasiklik: en kotu/ortalama O(n^2); zaten sirali dizide O(n).
// ---------------------------------------------------------------------------
void insertionSortSayfa(KitapBilgi dizi[], int n, long long& karsilastirma, long long& kaydirma) {
    karsilastirma = 0;                                  // Sayaclari sifirla
    kaydirma = 0;
    for (int i = 1; i < n; i++) {                       // 0. eleman tek basina sirali kabul edilir; 1'den basla
        KitapBilgi anahtar = dizi[i];                   // Yerlestirilecek eleman (anahtar) kopyalanir
        int j = i - 1;                                  // Sirali bolumun son elemanindan geriye dogru bak
        while (j >= 0) {                                // Dizinin basina kadar git
            karsilastirma++;                            // Her karsilastirmayi say
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {   // Eleman anahtardan buyukse saga kaydirilmali
                dizi[j + 1] = dizi[j];                  // Elemani bir saga kaydir
                kaydirma++;                             // Kaydirmayi say
                j--;                                    // Bir sol elemana gec
            } else {
                break;                                  // Dogru yer bulundu, aramayi durdur
            }
        }
        dizi[j + 1] = anahtar;                          // Anahtari bosalan dogru konuma yerlestir
    }
}

// ---------------------------------------------------------------------------
// partitionID: Quick Sort'un bolumleme (partition) adimi.
// Son eleman PIVOT secilir. Pivottan kucuk/esit olanlar sola, buyukler saga toplanir.
// Pivot dogru konumuna yerlestirilir ve bu konum (indis) dondurulur.
// static: sadece bu dosyada kullanilan yardimci fonksiyon.
// ---------------------------------------------------------------------------
static int partitionID(KitapBilgi dizi[], int sol, int sag, long long& karsilastirma, long long& takas) {
    int pivotID = dizi[sag].kitapID;                    // Pivot: bolumun en sagdaki elemaninin ID'si
    int i = sol - 1;                                    // i: "pivottan kucuk/esit" bolgenin son indisi

    for (int j = sol; j < sag; j++) {                   // Pivot disindaki tum elemanlari tara
        karsilastirma++;                                // Her pivot karsilastirmasini say
        if (dizi[j].kitapID <= pivotID) {               // Eleman pivottan kucuk veya esitse sol bolgeye ait
            i++;                                        // Sol bolgeyi bir genislet
            if (i != j) {                               // Ayni elemanin kendiyle takasini sayma
                swap(dizi[i], dizi[j]);                 // Elemani sol bolgeye tasi
                takas++;
            }
        }
    }
    if (i + 1 != sag) {                                 // Pivot zaten dogru yerdeyse takas gereksiz
        swap(dizi[i + 1], dizi[sag]);                   // Pivotu sol bolgenin hemen sagina yerlestir
        takas++;
    }
    return i + 1;                                       // Pivotun nihai (siralanmis) indisi
}

// ---------------------------------------------------------------------------
// quickSortID: QUICK SORT - kitap ID'sine gore kucukten buyuge siralar (bol-ve-fethet).
// Dizi pivot etrafinda ikiye bolunur, iki yari ozyineleme ile ayri ayri siralanir.
// Karmasiklik: ortalama O(n log n); en kotu O(n^2) (ornegin zaten sirali dizi + son eleman pivot).
// ---------------------------------------------------------------------------
void quickSortID(KitapBilgi dizi[], int sol, int sag, long long& karsilastirma, long long& takas) {
    if (sol < sag) {                                    // Taban durum: tek veya sifir elemanli bolum zaten siralidir
        int pi = partitionID(dizi, sol, sag, karsilastirma, takas);   // Bolumle; pi = pivotun kesin konumu
        quickSortID(dizi, sol, pi - 1, karsilastirma, takas);         // Pivotun SOLUNU ozyineleme ile sirala
        quickSortID(dizi, pi + 1, sag, karsilastirma, takas);         // Pivotun SAGINI ozyineleme ile sirala
    }
}

// ---------------------------------------------------------------------------
// binarySearchID: BINARY SEARCH - ID'ye gore SIRALI dizide ikili arama. O(log n).
// Her adimda ortadaki elemana bakar ve arama araligini yariya indirir.
// Bulursa dizi indisini, bulamazsa -1 dondurur. adimSayisi'na adim sayisini yazar.
// ONEMLI: Dizi ID'ye gore sirali degilse sonuc yanlis olur.
// ---------------------------------------------------------------------------
int binarySearchID(const KitapBilgi dizi[], int n, int arananID, int& adimSayisi) {
    adimSayisi = 0;                                     // Adim sayacini sifirla
    int sol = 0;                                        // Arama araliginin sol siniri
    int sag = n - 1;                                    // Arama araliginin sag siniri

    while (sol <= sag) {                                // Aralik bosalmadiysa ara
        adimSayisi++;                                   // Her orta eleman kontrolu bir adimdir
        int orta = sol + (sag - sol) / 2;               // Orta indis (sol+sag)/2 yerine tasmayi onleyen guvenli formul

        if (dizi[orta].kitapID == arananID) {           // Aranan ID ortada mi?
            return orta;                                // Bulundu: indisi dondur
        } else if (dizi[orta].kitapID < arananID) {     // Ortadaki kucukse aranan sag yarida
            sol = orta + 1;                             // Sol siniri ortanin sagina tasi
        } else {                                        // Ortadaki buyukse aranan sol yarida
            sag = orta - 1;                             // Sag siniri ortanin soluna tasi
        }
    }
    return -1;                                          // Aralik bitti, ID dizide yok
}

// ---------------------------------------------------------------------------
// modul3DemoCalistir: Hizli demo icin tum algoritmalari otomatik calistirir.
// Her algoritma ayni verinin KOPYASI uzerinde calisir; boylece kaynak dizi bozulmaz
// ve sayilar adil karsilastirilir.
// ---------------------------------------------------------------------------
void modul3DemoCalistir(int testArananID1, int testArananID2) {
    KitapBilgi* kaynakDizi = nullptr;                   // Bagli listeden gelecek dizi
    int n = 0;                                          // Eleman sayisi
    katalogDiziyeAktar(kaynakDizi, n);                  // Modul 1'deki bagli listeyi diziye kopyala

    if (n == 0 || kaynakDizi == nullptr) {              // Bos katalog kontrolu
        cout << "[UYARI] Katalog bos oldugu icin siralama/arama yapilamiyor." << endl;
        return;
    }

    KitapBilgi* bubbleDizi = new KitapBilgi[n];         // Her algoritma icin ayri kopya dizisi
    KitapBilgi* insertionDizi = new KitapBilgi[n];
    KitapBilgi* quickDizi = new KitapBilgi[n];

    for (int i = 0; i < n; i++) {                       // Kaynak diziyi uc kopyaya aktar
        bubbleDizi[i] = kaynakDizi[i];
        insertionDizi[i] = kaynakDizi[i];
        quickDizi[i] = kaynakDizi[i];
    }

    long long bKars = 0, bTakas = 0;                    // Bubble Sort sayaclari
    bubbleSortSayfa(bubbleDizi, n, bKars, bTakas);      // Sayfa sayisina gore Bubble Sort

    long long iKars = 0, iKaydirma = 0;                 // Insertion Sort sayaclari
    insertionSortSayfa(insertionDizi, n, iKars, iKaydirma);   // Sayfa sayisina gore Insertion Sort

    diziKitapListele(insertionDizi, n, "SAYFA SAYISINA GORE SIRALI KATALOG (KUCUKTEN BUYUGE)");   // Sirali sonucu goster
    cout << "\n[KARSILASTIRMA RAPORU - SAYFA SAYISINA GORE]" << endl;
    cout << "  Bubble Sort    -> Karsilastirma: " << bKars << " | Takas: " << bTakas << endl;
    cout << "  Insertion Sort -> Karsilastirma: " << iKars << " | Kaydirma: " << iKaydirma << endl;

    long long qKars = 0, qTakas = 0;                    // Quick Sort sayaclari
    quickSortID(quickDizi, 0, n - 1, qKars, qTakas);    // ID'ye gore Quick Sort (tum dizi: 0 ... n-1)
    diziKitapListele(quickDizi, n, "QUICK SORT: KITAP ID DEGERINE GORE SIRALI KATALOG");
    cout << "  Quick Sort     -> Karsilastirma: " << qKars << " | Takas: " << qTakas << endl;

    int adim1 = 0;                                      // 1. aramanin adim sayisi
    int idx1 = binarySearchID(quickDizi, n, testArananID1, adim1);   // ID'ye gore sirali dizide ara
    cout << "\n[BINARY SEARCH TEST 1 - Aranan ID: " << testArananID1 << "]" << endl;
    if (idx1 != -1) {                                   // -1 degilse bulundu
        cout << "  Sonuc: BULUNDU (Indis: " << idx1 << ", Adim Sayisi: " << adim1 << ") -> "
             << quickDizi[idx1].kitapAdi << " (" << quickDizi[idx1].yazarAdi << ")" << endl;
    } else {
        cout << "  Sonuc: BULUNAMADI (Adim Sayisi: " << adim1 << ")" << endl;
    }

    int adim2 = 0;                                      // 2. aramanin adim sayisi (genelde bulunamayan ID ile denenir)
    int idx2 = binarySearchID(quickDizi, n, testArananID2, adim2);
    cout << "[BINARY SEARCH TEST 2 - Aranan ID: " << testArananID2 << "]" << endl;
    if (idx2 != -1) {
        cout << "  Sonuc: BULUNDU (Indis: " << idx2 << ", Adim Sayisi: " << adim2 << ")" << endl;
    } else {
        cout << "  Sonuc: BULUNAMADI (Adim Sayisi: " << adim2 << ")" << endl;
    }

    delete[] kaynakDizi;                                // new[] ile ayrilan her dizi delete[] ile serbest birakilir
    delete[] bubbleDizi;
    delete[] insertionDizi;
    delete[] quickDizi;
}

// ---------------------------------------------------------------------------
// modul3Menu: Modul 3 alt menusu. Her secimde guncel katalog diziye aktarilir,
// islem bitince dizi delete[] ile silinir.
// ---------------------------------------------------------------------------
void modul3Menu() {
    int secim = -1;
    while (secim != 0) {
        cout << "\n=======================================================" << endl;
        cout << "[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]" << endl;
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)" << endl;
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1 || secim == 2) {                 // Her iki secenek de once diziye aktarim ister
            KitapBilgi* kaynakDizi = nullptr;           // Aktarilacak dizi
            int n = 0;                                  // Eleman sayisi
            katalogDiziyeAktar(kaynakDizi, n);          // Bagli listeden diziye kopyala

            if (n == 0 || kaynakDizi == nullptr) {      // Katalog bossa algoritma calistirilmaz
                cout << "[UYARI] Kitap katalogu bos! Once Modul 1'den kitap ekleyiniz." << endl;
                continue;                               // Menunun basina don (dizi nullptr oldugu icin sizinti yok)
            }

            if (secim == 1) {                           // --- Bubble ve Insertion karsilastirmasi ---
                KitapBilgi* bubbleDizi = new KitapBilgi[n];       // Her algoritma icin bagimsiz kopya
                KitapBilgi* insertionDizi = new KitapBilgi[n];
                for (int i = 0; i < n; i++) {
                    bubbleDizi[i] = kaynakDizi[i];
                    insertionDizi[i] = kaynakDizi[i];
                }

                long long bKars = 0, bTakas = 0;
                bubbleSortSayfa(bubbleDizi, n, bKars, bTakas);

                long long iKars = 0, iKaydirma = 0;
                insertionSortSayfa(insertionDizi, n, iKars, iKaydirma);

                diziKitapListele(bubbleDizi, n, "BUBBLE SORT SONUCU (SAYFA SAYISINA GORE)");
                diziKitapListele(insertionDizi, n, "INSERTION SORT SONUCU (SAYFA SAYISINA GORE)");

                cout << "\n--- ALGORITMA PERFORMANS KARSILASTIRMASI ---" << endl;
                cout << "Bubble Sort    -> Karsilastirma Sayisi: " << bKars
                     << " | Takas Sayisi: " << bTakas << endl;
                cout << "Insertion Sort -> Karsilastirma Sayisi: " << iKars
                     << " | Kaydirma Sayisi: " << iKaydirma << endl;

                delete[] bubbleDizi;                    // Gecici kopyalari serbest birak
                delete[] insertionDizi;
            } else if (secim == 2) {                    // --- Quick Sort + Binary Search ---
                long long qKars = 0, qTakas = 0;
                quickSortID(kaynakDizi, 0, n - 1, qKars, qTakas);   // Diziyi ID'ye gore sirala (Binary Search on kosulu)

                diziKitapListele(kaynakDizi, n, "QUICK SORT SONUCU (KITAP ID'YE GORE SIRALI)");
                cout << "\nQuick Sort -> Karsilastirma Sayisi: " << qKars
                     << " | Takas Sayisi: " << qTakas << endl;

                int arananID = tamSayiOku("\nBinary Search ile aranacak Kitap ID giriniz: ");   // Kullanici aranacak ID'yi girer
                int adimSayisi = 0;
                int sonucIndis = binarySearchID(kaynakDizi, n, arananID, adimSayisi);

                if (sonucIndis != -1) {                 // Bulundu
                    cout << "[BULUNDU] Kitap ID " << arananID << " dizinin " << sonucIndis
                         << ". indisinde bulundu! (Arama Adim Sayisi: " << adimSayisi << ")" << endl;
                    cout << "  Kitap Adi : " << kaynakDizi[sonucIndis].kitapAdi << endl;
                    cout << "  Yazar Adi : " << kaynakDizi[sonucIndis].yazarAdi << endl;
                    cout << "  Sayfa     : " << kaynakDizi[sonucIndis].sayfaSayisi << endl;
                } else {                                // Bulunamadi
                    cout << "[BULUNAMADI] Kitap ID " << arananID
                         << " katalogda mevcut degil! (Arama Adim Sayisi: " << adimSayisi << ")" << endl;
                }
            }

            delete[] kaynakDizi;                        // Ana aktarim dizisini serbest birak
        } else if (secim == 0) {                        // --- Ana menuye don ---
            cout << "Ana menuye donuluyor..." << endl;
        } else {                                        // --- Gecersiz secim ---
            cout << "[HATA] Gecersiz secim! Lutfen 0-2 arasinda bir deger giriniz." << endl;
        }
    }
}
