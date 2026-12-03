#ifndef MODUL3_H   // Header guard: cift include korumasi
#define MODUL3_H

#include "ortak.h"     // KitapBilgi yapisi icin

using namespace std;

// --- Siralama algoritmalari (DIZI uzerinde calisir) ---
// karsilastirma / takas / kaydirma parametreleri referanstir (&); fonksiyon bu sayaclari
// doldurarak algoritma performansini cagirana raporlar.
void bubbleSortSayfa(KitapBilgi dizi[], int n, long long& karsilastirma, long long& takas);       // Sayfa sayisina gore Bubble Sort
void insertionSortSayfa(KitapBilgi dizi[], int n, long long& karsilastirma, long long& kaydirma); // Sayfa sayisina gore Insertion Sort
void quickSortID(KitapBilgi dizi[], int sol, int sag, long long& karsilastirma, long long& takas);// ID'ye gore Quick Sort (sol/sag = sinirlar)

// --- Ikili arama (ID'ye gore SIRALI dizi uzerinde) ---
// Bulursa dizideki indisi, bulamazsa -1 dondurur; adimSayisi'na kac adimda bittigini yazar.
int binarySearchID(const KitapBilgi dizi[], int n, int arananID, int& adimSayisi);

// --- Yardimci yazdirma ve demo fonksiyonlari ---
void diziKitapListele(const KitapBilgi dizi[], int n, const string& baslik);  // Diziyi tablo olarak yazdirir
void modul3DemoCalistir(int testArananID1, int testArananID2);                // Hizli demo icin tum algoritmalari otomatik calistirir

// --- Modul 3 alt menusu ---
void modul3Menu();

#endif // MODUL3_H
