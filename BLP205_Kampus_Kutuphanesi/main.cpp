#include <iostream>     // cout / endl icin
#include "ortak.h"      // tamSayiOku() ve KitapBilgi
#include "modul1.h"     // Modul 1 fonksiyonlari (kitap listesi, duyuru, dosya)
#include "modul2.h"     // Modul 2 fonksiyonlari (stack, queue)
#include "modul3.h"     // Modul 3 fonksiyonlari (siralama, arama)
#include "modul4.h"     // Modul 4 fonksiyonlari (graf)

using namespace std;

// ---------------------------------------------------------------------------
// hizliTamDemo: Sunum/test sirasinda tek tusla dort modulun ana
// fonksiyonlarini sirayla calistirir. Kullanicidan girdi beklemez.
// ---------------------------------------------------------------------------
void hizliTamDemo() {
    cout << "\n=================================================================" << endl;   // Ust cizgi
    cout << "          HIZLI TAM DEMO: 4 MODULUN TUM FONKSIYONLARI" << endl;                // Baslik
    cout << "=================================================================" << endl;     // Alt cizgi

    cout << "\n>>> [1/4] MODUL 1: BAGLI LISTELER VE DOSYA ISLEMLERI <<<" << endl;
    kitaplariIleriListele();                 // Kitaplari next baglantisiyla bastan sona yazdir
    kitaplariGeriListele();                  // Kitaplari prev baglantisiyla sondan basa yazdir
    katalogAnalizi(300);                     // Istatistikleri goster; 300 sayfadan uzun kitaplari filtrele
    duyurulariListele();                     // Dairesel duyuru listesinde bir tam tur at
    if (katalogDosyayaYaz("kutuphane_katalog.txt")) {        // Dosyaya yazma basarili olduysa
        katalogDosyadanOku("kutuphane_katalog.txt");         // ayni dosyayi tekrar acip oku ve goster
    }

    cout << "\n>>> [2/4] MODUL 2: YIGIN (STACK) VE KUYRUK (QUEUE) <<<" << endl;
    bekleyenKuyruguListele();                // Kuyrugun ilk halini FIFO sirasiyla goster
    siradakiOgrenciyeHizmetVer();            // Dequeue: siradaki ilk ogrenciye hizmet ver
    bekleyenKuyruguListele();                // Kuyruk bir kisi azalmis halde tekrar goster
    islemGecmisiniListele();                 // Yigini (LIFO) listele
    enSonIslemiGor();                        // Peek: en ustteki islemi cikarmadan goster

    cout << "\n>>> [3/4] MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI <<<" << endl;
    modul3DemoCalistir(104, 999);            // Binary Search icin 104 (var) ve 999 (yok) ID'lerini dene

    cout << "\n>>> [4/4] MODUL 4: GRAF VE KAMPUS ROTA ANALIZI <<<" << endl;
    komsulukMatrisiYazdir();                 // 6x6 komsuluk matrisini tablo olarak yazdir
    grafBFS(0);                              // 0 numarali binadan (Merkez Kutuphane) BFS gezinmesi
    grafDFS(0);                              // 0 numarali binadan DFS gezinmesi
    dijkstraEnKisaYol(0, 3);                 // Merkez Kutuphane -> Ogrenci Isleri en kisa rota
    dijkstraEnKisaYol(0, 5);                 // Merkez Kutuphane -> Konferans Salonu en kisa rota

    cout << "\n[OK] Hizli tam demo basariyla tamamlandi!" << endl;
}

// ---------------------------------------------------------------------------
// main: Program giris noktasi. Ornek verileri yukler, ana menuyu gosterir ve
// kullanici 0 secene kadar secilen modulu calistirir.
// ---------------------------------------------------------------------------
int main() {
    // Baslangic testleri icin ornek verileri bellege yukle (kitap, duyuru, ogrenci kuyrugu)
    modul1OrnekVeriYukle();      // 6 kitap + 3 duyuru ekler
    modul2OrnekVeriYukle();      // 1 yigin kaydi + 3 ogrenciyi kuyruga ekler
    cout << "[OK] Tum moduller icin ornek veriler basariyla bellege yuklendi!" << endl;

    int secim = -1;              // Menu secimi; 0 olmayan bir degerle baslatilir ki dongu en az bir kez calissin
    while (secim != 0) {         // Kullanici 0 (cikis) secene kadar menuyu tekrar tekrar goster
        cout << "\n=================================================================" << endl;
        cout << "DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI" << endl;
        cout << "KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU (C++)" << endl;
        cout << "=================================================================" << endl;
        cout << "[1] MODUL 1 (1. Ogrenci): Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya" << endl;
        cout << "[2] MODUL 2 (2. Ogrenci): Yigin (Stack Undo) ve Kuyruk (Queue Sira)" << endl;
        cout << "[3] MODUL 3 (3. Ogrenci): Siralama ve Arama Algoritmalari" << endl;
        cout << "[4] MODUL 4 (4. Ogrenci): Graf (Graph Matris, BFS, DFS, En Kisa Yol)" << endl;
        cout << "[5] HIZLI TAM DEMO: 4 Modulun Tum Fonksiyonlarini Sirayla Calistir" << endl;
        cout << "[0] Bellegi Temizle (delete) ve Cikis" << endl;
        secim = tamSayiOku("Seciminiz: ");   // Guvenli sayi okuma: harf girilirse tekrar sorar

        if (secim == 1) {                    // 1 -> Modul 1 alt menusune gir
            modul1Menu();
        } else if (secim == 2) {             // 2 -> Modul 2 alt menusune gir
            modul2Menu();
        } else if (secim == 3) {             // 3 -> Modul 3 alt menusune gir
            modul3Menu();
        } else if (secim == 4) {             // 4 -> Modul 4 alt menusune gir
            modul4Menu();
        } else if (secim == 5) {             // 5 -> Tum modullerin otomatik demosu
            hizliTamDemo();
        } else if (secim == 0) {             // 0 -> Cikis: once bellegi temizle
            modul1Temizle();                 // Kitap ve duyuru dugumlerini delete et (bellek sizintisini onler)
            modul2Temizle();                 // Yigin ve kuyruk dugumlerini delete et
            cout << "[OK] Dinamik bellek (new ile ayrilan tum dugumler) delete ile temizlendi." << endl;
            cout << "Programdan cikiliyor. Iyi calismalar!" << endl;
        } else {                             // 0-5 disindaki her sayi gecersiz secimdir
            cout << "[HATA] Gecersiz secim! Lutfen 0-5 arasinda bir deger giriniz." << endl;
        }
    }

    return 0;                                // Program basariyla sonlandi (isletim sistemine 0 dondur)
}
