#include "modul4.h"     // Bu dosyanin baslik dosyasi (BINA_SAYISI ve fonksiyon bildirimleri)
#include "ortak.h"      // tamSayiOku() yardimci fonksiyonu
#include <iostream>     // cout / endl
#include <iomanip>      // setw, left, right: tablo hizalama
#include <climits>      // INT_MAX: "sonsuz" mesafeyi temsil etmek icin

using namespace std;

// Kampus birimleri (graf dugumleri). Dizinin indisi = bina numarasi (dugum numarasi).
static const string BINA_ADLARI[BINA_SAYISI] = {
    "Merkez Kutuphane",              // 0
    "MYO Bilgisayar Laboratuvari",   // 1
    "Muhendislik Binasi",            // 2
    "Ogrenci Isleri",                // 3
    "Yemekhane ve Sosyal Alan",      // 4
    "Konferans Salonu"               // 5
};

// ---------------------------------------------------------------------------
// KOMSULUK MATRISI: Grafin iki boyutlu dizi ile gosterimi.
// KOMSULUK_MATRISI[i][j] = i ve j binalari arasindaki yurume mesafesi (metre).
// 0 degeri: ya dugumun kendisi (kose capraz) ya da dogrudan yol YOK demektir.
// Graf yonsuzdur (iki yonlu yol): matris kose capraza gore simetriktir, yani [i][j] == [j][i].
// ---------------------------------------------------------------------------
static const int KOMSULUK_MATRISI[BINA_SAYISI][BINA_SAYISI] = {
    //  0    1    2    3    4    5
    {   0, 120, 200, 350,   0,   0 }, // 0: Merkez Kutuphane  -> 1'e 120 m, 2'ye 200 m, 3'e 350 m
    { 120,   0,  90,   0, 180,   0 }, // 1: MYO Bilgisayar Lab -> 0'a 120 m, 2'ye 90 m, 4'e 180 m
    { 200,  90,   0, 130,   0, 220 }, // 2: Muhendislik Binasi -> 0'a 200 m, 1'e 90 m, 3'e 130 m, 5'e 220 m
    { 350,   0, 130,   0, 110, 160 }, // 3: Ogrenci Isleri     -> 0'a 350 m, 2'ye 130 m, 4'e 110 m, 5'e 160 m
    {   0, 180,   0, 110,   0, 140 }, // 4: Yemekhane          -> 1'e 180 m, 3'e 110 m, 5'e 140 m
    {   0,   0, 220, 160, 140,   0 }  // 5: Konferans Salonu   -> 2'ye 220 m, 3'e 160 m, 4'e 140 m
};

// ---------------------------------------------------------------------------
// kampusBinalariniListele: Bina numaralarini ve adlarini yazdirir.
// Kullanici BFS/DFS/Dijkstra icin numara girmeden once gormesi icin kullanilir.
// ---------------------------------------------------------------------------
void kampusBinalariniListele() {
    cout << "\n--- KAMPUS BIRIMLERI ---" << endl;
    for (int i = 0; i < BINA_SAYISI; i++) {                         // Tum binalari sirayla yazdir
        cout << "  [" << i << "] " << BINA_ADLARI[i] << endl;
    }
}

// ---------------------------------------------------------------------------
// komsulukMatrisiYazdir: 2 boyutlu komsuluk matrisini satir/sutun basliklariyla tablo olarak yazdirir.
// ---------------------------------------------------------------------------
void komsulukMatrisiYazdir() {
    kampusBinalariniListele();                                      // Once bina numaralarini goster
    cout << "\n--- KAMPUS KOMSULUK MATRISI (MESAFELER METRE CINSINDEN) ---" << endl;
    cout << left << setw(33) << "Bina \\ Hedef";                     // Sol ust kose basligi ('\\' = tek ters bolu karakteri)
    for (int j = 0; j < BINA_SAYISI; j++) {                         // Sutun basliklari: [0] [1] ... [5]
        cout << right << setw(7) << ("[" + to_string(j) + "]");
    }
    cout << endl << string(75, '-') << endl;                        // Baslik altina ayirici cizgi

    for (int i = 0; i < BINA_SAYISI; i++) {                         // Her satir bir kaynak bina
        cout << left << setw(33) << ("[" + to_string(i) + "] " + BINA_ADLARI[i]);   // Satir basligi: bina no ve adi
        for (int j = 0; j < BINA_SAYISI; j++) {                     // Satirdaki her sutun bir hedef bina
            cout << right << setw(7) << KOMSULUK_MATRISI[i][j];     // i'den j'ye mesafe
        }
        cout << endl;                                               // Satir sonu
    }
}

// ---------------------------------------------------------------------------
// grafBFS: GENISLIK ONCELIKLI ARAMA (Breadth-First Search).
// Baslangic dugumunden baslar, once tum komsulari, sonra komsularin komsularini
// katman katman gezer. KUYRUK (FIFO) kullanir.
// Matris gosteriminde karmasiklik: O(V^2), V = dugum sayisi.
// ---------------------------------------------------------------------------
void grafBFS(int baslangic) {
    if (baslangic < 0 || baslangic >= BINA_SAYISI) {                // Gecersiz bina numarasi kontrolu
        cout << "[HATA] Gecersiz bina numarasi! Lutfen 0-" << (BINA_SAYISI - 1) << " arasi giriniz." << endl;
        return;
    }

    bool ziyaretEdildi[BINA_SAYISI] = {false};     // Hangi binalar ziyaret edildi? (hepsi baslangicta false)
    int kuyruk[BINA_SAYISI];                       // Dizi tabanli basit kuyruk (her dugum en fazla bir kez girer)
    int front = 0, rear = 0;                       // front: kuyruk basi, rear: bir sonraki bos yer

    ziyaretEdildi[baslangic] = true;               // Baslangic dugumunu ziyaret edilmis isaretle
    kuyruk[rear++] = baslangic;                    // Baslangic dugumunu kuyruga ekle (Enqueue)

    cout << "\n--- BFS (GENISLIK ONCELIKLI ARAMA) GEZINMESI ---" << endl;
    cout << "Baslangic Birimi: [" << baslangic << "] " << BINA_ADLARI[baslangic] << endl;
    cout << "Ziyaret Sirasi  : ";

    bool ilk = true;                               // Ilk dugumden once " -> " yazdirmamak icin bayrak
    while (front < rear) {                         // Kuyruk bos olana kadar devam et
        int u = kuyruk[front++];                   // Kuyruktan bir dugum cikar (Dequeue)
        if (!ilk) cout << " -> ";                  // Ilk dugum disinda ok isareti koy
        cout << "[" << u << "] " << BINA_ADLARI[u];// Dugumu ziyaret et (ekrana yazdir)
        ilk = false;

        for (int v = 0; v < BINA_SAYISI; v++) {    // u'nun tum olasi komsularini tara (matrisin u. satiri)
            if (KOMSULUK_MATRISI[u][v] > 0 && !ziyaretEdildi[v]) {   // Yol var (>0) ve v daha once gorulmediyse
                ziyaretEdildi[v] = true;           // v'yi hemen isaretle (kuyruga iki kez girmesin)
                kuyruk[rear++] = v;                // v'yi kuyruga ekle
            }
        }
    }
    cout << endl;
}

// ---------------------------------------------------------------------------
// dfsYardimci: DFS'nin OZYINELEMELI (recursive) yardimci fonksiyonu.
// Bir dugumu ziyaret eder, sonra ziyaret edilmemis ilk komsusuna derinlemesine iner.
// ilk: referans parametre; " -> " yazdirma kararini tum cagrilar arasinda paylasir.
// ---------------------------------------------------------------------------
static void dfsYardimci(int u, bool ziyaretEdildi[], bool& ilk) {
    ziyaretEdildi[u] = true;                       // u'yu ziyaret edilmis isaretle
    if (!ilk) cout << " -> ";                      // Ilk dugum disinda ok isareti koy
    cout << "[" << u << "] " << BINA_ADLARI[u];    // u'yu ekrana yazdir
    ilk = false;

    for (int v = 0; v < BINA_SAYISI; v++) {        // u'nun komsularini kucuk numaradan buyuge dogru tara
        if (KOMSULUK_MATRISI[u][v] > 0 && !ziyaretEdildi[v]) {   // Yol var ve v ziyaret edilmediyse
            dfsYardimci(v, ziyaretEdildi, ilk);    // Ozyineleme: v'den derinlemesine devam et (cagri yigini kullanilir)
        }
    }
}

// ---------------------------------------------------------------------------
// grafDFS: DERINLIK ONCELIKLI ARAMA (Depth-First Search).
// Bir yolu sonuna kadar izler, tikaninca geri doner ve baska yola sapar.
// ---------------------------------------------------------------------------
void grafDFS(int baslangic) {
    if (baslangic < 0 || baslangic >= BINA_SAYISI) {                // Gecersiz bina numarasi kontrolu
        cout << "[HATA] Gecersiz bina numarasi! Lutfen 0-" << (BINA_SAYISI - 1) << " arasi giriniz." << endl;
        return;
    }

    bool ziyaretEdildi[BINA_SAYISI] = {false};     // Ziyaret durumlari (hepsi false)
    bool ilk = true;                               // Ok isareti yonetimi icin bayrak

    cout << "\n--- DFS (DERINLIK ONCELIKLI ARAMA) GEZINMESI ---" << endl;
    cout << "Baslangic Birimi: [" << baslangic << "] " << BINA_ADLARI[baslangic] << endl;
    cout << "Ziyaret Sirasi  : ";
    dfsYardimci(baslangic, ziyaretEdildi, ilk);    // Ozyinelemeli gezinmeyi baslat
    cout << endl;
}

// ---------------------------------------------------------------------------
// dijkstraEnKisaYol: DIJKSTRA algoritmasi - agirlikli grafta iki nokta arasindaki
// en kisa mesafeyi ve izlenen rotayi bulur. Kenar agirliklari NEGATIF olmamalidir.
// Her adimda, islenmemis dugumler icinden baslangica en yakin olani secer ve
// komsulari uzerinden mesafeleri iyilestirir (gevsetme / relaxation).
// Matris + dizi taramasi ile karmasiklik: O(V^2).
// ---------------------------------------------------------------------------
void dijkstraEnKisaYol(int baslangic, int hedef) {
    if (baslangic < 0 || baslangic >= BINA_SAYISI || hedef < 0 || hedef >= BINA_SAYISI) {   // Iki numara da gecerli mi?
        cout << "[HATA] Gecersiz bina numarasi! Lutfen 0-" << (BINA_SAYISI - 1) << " arasi giriniz." << endl;
        return;
    }

    int mesafe[BINA_SAYISI];                       // mesafe[i]: baslangictan i'ye bulunan en kisa mesafe
    bool islendi[BINA_SAYISI];                     // islendi[i]: i'nin en kisa mesafesi kesinlesti mi?
    int onceki[BINA_SAYISI];                       // onceki[i]: en kisa yolda i'den hemen ONCEKI dugum (rotayi geri izlemek icin)

    for (int i = 0; i < BINA_SAYISI; i++) {        // Baslangic degerleri
        mesafe[i] = INT_MAX;                       // Henuz ulasilamadi: "sonsuz" mesafe
        islendi[i] = false;                        // Hicbiri islenmedi
        onceki[i] = -1;                            // Oncekisi yok (-1)
    }
    mesafe[baslangic] = 0;                         // Baslangictan kendisine mesafe 0

    for (int adim = 0; adim < BINA_SAYISI - 1; adim++) {   // En fazla V-1 kez dugum sec
        int enKisa = INT_MAX;                      // Bu turdaki en kucuk mesafe
        int u = -1;                                // En yakin islenmemis dugum (-1 = bulunamadi)

        for (int i = 0; i < BINA_SAYISI; i++) {    // Islenmemis dugumler arasinda en yakini bul
            if (!islendi[i] && mesafe[i] < enKisa) {
                enKisa = mesafe[i];
                u = i;
            }
        }

        if (u == -1) break;                        // Kalan dugumlere ulasilamiyor (graf bagli degil): dongu biter
        islendi[u] = true;                         // u'nun mesafesi artik kesin

        for (int v = 0; v < BINA_SAYISI; v++) {    // u'nun komsulari uzerinden mesafeleri iyilestir
            // Kosullar: v islenmemis, u-v arasinda yol var (>0) ve u'ya ulasilabiliyor (INT_MAX'a toplama tasmasini onler)
            if (!islendi[v] && KOMSULUK_MATRISI[u][v] > 0 && mesafe[u] != INT_MAX) {
                int yeniMesafe = mesafe[u] + KOMSULUK_MATRISI[u][v];   // u uzerinden v'ye giden yolun toplam uzunlugu
                if (yeniMesafe < mesafe[v]) {      // Bu yol eskisinden kisaysa
                    mesafe[v] = yeniMesafe;        // En kisa mesafeyi guncelle
                    onceki[v] = u;                 // v'ye u uzerinden gelindigini kaydet
                }
            }
        }
    }

    cout << "\n--- DIJKSTRA EN KISA KAMPUS ROTASI ---" << endl;
    cout << "Baslangic : [" << baslangic << "] " << BINA_ADLARI[baslangic] << endl;
    cout << "Hedef     : [" << hedef << "] " << BINA_ADLARI[hedef] << endl;

    if (mesafe[hedef] == INT_MAX) {                // Hedefe hic ulasilamadiysa rota yoktur
        cout << "[UYARI] Secilen iki kampus birimi arasinda ulasilabilir rota bulunamadi." << endl;
        return;
    }

    // Rotayi HEDEFTEN BASLANGICA dogru onceki[] zincirini izleyerek topla
    int rota[BINA_SAYISI];                         // Rotadaki dugumler (hedeften baslangica sirali)
    int rotaUzunlugu = 0;                          // Rotadaki dugum sayisi
    int curr = hedef;                              // Hedeften basla
    while (curr != -1) {                           // Baslangic dugumunun oncekisi -1'dir; oraya varinca dur
        rota[rotaUzunlugu++] = curr;               // Dugumu rotaya ekle
        curr = onceki[curr];                       // Bir onceki dugume gec
    }

    cout << "En Kisa Mesafe : " << mesafe[hedef] << " metre" << endl;
    cout << "Izlenen Rota   : ";
    for (int i = rotaUzunlugu - 1; i >= 0; i--) {  // Rota ters toplandigi icin sondan basa yazdirarak dogru sirayi elde et
        cout << "[" << rota[i] << "] " << BINA_ADLARI[rota[i]];
        if (i > 0) cout << " -> ";                 // Son dugum disinda ok isareti koy
    }
    cout << endl;
}

// ---------------------------------------------------------------------------
// modul4Menu: Modul 4 alt menusu. Kullanici 0 secene kadar calisir.
// ---------------------------------------------------------------------------
void modul4Menu() {
    int secim = -1;
    while (secim != 0) {
        cout << "\n=======================================================" << endl;
        cout << "[MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI]" << endl;
        cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)" << endl;
        cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi" << endl;
        cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi" << endl;
        cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {                                          // --- Komsuluk matrisi ---
            komsulukMatrisiYazdir();
        } else if (secim == 2) {                                   // --- BFS ---
            kampusBinalariniListele();                             // Kullanici numarayi gorerek secsin
            int baslangic = tamSayiOku("Baslangic bina numarasi (0-5): ");
            grafBFS(baslangic);                                    // Gecersiz numarayi fonksiyon kendisi kontrol eder
        } else if (secim == 3) {                                   // --- DFS ---
            kampusBinalariniListele();
            int baslangic = tamSayiOku("Baslangic bina numarasi (0-5): ");
            grafDFS(baslangic);
        } else if (secim == 4) {                                   // --- Dijkstra ---
            kampusBinalariniListele();
            int baslangic = tamSayiOku("Baslangic bina numarasi (0-5): ");
            int hedef = tamSayiOku("Hedef bina numarasi (0-5): ");
            dijkstraEnKisaYol(baslangic, hedef);
        } else if (secim == 0) {                                   // --- Ana menuye don ---
            cout << "Ana menuye donuluyor..." << endl;
        } else {                                                   // --- Gecersiz secim ---
            cout << "[HATA] Gecersiz secim! Lutfen 0-4 arasinda bir deger giriniz." << endl;
        }
    }
}
