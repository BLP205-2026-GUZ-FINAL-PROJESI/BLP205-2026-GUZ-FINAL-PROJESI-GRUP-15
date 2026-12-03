#ifndef MODUL4_H   // Header guard: cift include korumasi
#define MODUL4_H

#include <string>      // string sinifi icin

using namespace std;

// Kampuste kac birim (graf dugumu) oldugunu belirleyen sabit.
// Komsuluk matrisi BINA_SAYISI x BINA_SAYISI boyutundadir.
const int BINA_SAYISI = 6;

// --- Kampus grafi islemleri ---
void kampusBinalariniListele();            // Bina numaralarini ve adlarini yazdirir
void komsulukMatrisiYazdir();              // 2 boyutlu komsuluk matrisini tablo halinde yazdirir
void grafBFS(int baslangic);               // Genislik oncelikli arama (kuyruk kullanir)
void grafDFS(int baslangic);               // Derinlik oncelikli arama (ozyineleme kullanir)
void dijkstraEnKisaYol(int baslangic, int hedef);  // Iki bina arasindaki en kisa yurume mesafesi ve rota

// --- Modul 4 alt menusu ---
void modul4Menu();

#endif // MODUL4_H
