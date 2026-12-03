#include "modul2.h"     // Bu dosyanin baslik dosyasi (StackNode, QueueNode, bildirimler)
#include "ortak.h"      // tamSayiOku() ve satirOku() yardimci fonksiyonlari
#include <iostream>     // cout / endl
#include <iomanip>      // setw, left: tablo hizalama

using namespace std;

// --- YIGIN (STACK) icin global degiskenler (static: sadece bu dosyada gorunur) ---
static StackNode* stackTop = nullptr;     // Yiginin tepe (top) dugumu; yigin bossa nullptr
static int toplamIslemSayaci = 0;         // Her Push'ta artan sayac; islemlere sira numarasi verir

// --- KUYRUK (QUEUE) icin global degiskenler ---
static QueueNode* queueFront = nullptr;   // Kuyrugun BASI (hizmet verilecek ilk kisi); bossa nullptr
static QueueNode* queueRear = nullptr;    // Kuyrugun SONU (en son gelen kisi); bossa nullptr

// ---------------------------------------------------------------------------
// islemGecmisineEkle: STACK PUSH. Yeni kaydi yiginin TEPESINE ekler. O(1).
// Bagli listede "basa ekleme" yigindaki Push'a karsilik gelir.
// ---------------------------------------------------------------------------
void islemGecmisineEkle(const string& aciklama) {
    toplamIslemSayaci++;                                                       // Sira numarasini bir arttir
    StackNode* yeni = new StackNode{toplamIslemSayaci, aciklama, stackTop};    // Yeni dugumun next'i eski tepe olur
    stackTop = yeni;                                                           // Tepe artik yeni dugum
}

// ---------------------------------------------------------------------------
// sonIslemiGeriAl: STACK POP. Tepedeki kaydi yigindan cikarir ve bellegini serbest birakir.
// Yigin bossa uyari verir ve false doner (underflow korumasi).
// ---------------------------------------------------------------------------
bool sonIslemiGeriAl() {
    if (stackTop == nullptr) {                // Bos yigindan Pop yapilamaz
        cout << "[UYARI] Islem gecmisi yigini bos! Cikarilacak kayit yok." << endl;
        return false;
    }

    StackNode* silinecek = stackTop;          // Silinecek dugumu (tepe) yedekle
    cout << "[POP] En ustteki islem yigindan cikarildi -> [#"
         << silinecek->islemNo << "] " << silinecek->aciklama << endl;   // Cikarilan kaydi goster
    stackTop = stackTop->next;                // Tepe bir alttaki dugume iner
    delete silinecek;                         // Eski tepeyi bellekten sil
    return true;
}

// ---------------------------------------------------------------------------
// enSonIslemiGor: STACK PEEK / TOP. Tepedeki kaydi CIKARMADAN gosterir. O(1).
// ---------------------------------------------------------------------------
void enSonIslemiGor() {
    if (stackTop == nullptr) {                // Bos yigin kontrolu
        cout << "[BILGI] Islem gecmisi yigini su anda bos." << endl;
        return;
    }
    cout << "[PEEK / TOP] En son yapilan islem -> [#"
         << stackTop->islemNo << "] " << stackTop->aciklama << endl;     // Sadece okuma, yigin degismez
}

// ---------------------------------------------------------------------------
// islemGecmisiniListele: Yigini tepeden tabana yazdirir (LIFO: en yeni kayit en ustte).
// ---------------------------------------------------------------------------
void islemGecmisiniListele() {
    if (stackTop == nullptr) {                // Bos yigin kontrolu
        cout << "[BILGI] Islem gecmisi yigini bos." << endl;
        return;
    }

    cout << "\n--- ISLEM GECMISI YIGINI (STACK - LIFO) ---" << endl;
    StackNode* curr = stackTop;               // Gezinti tepeden baslar
    bool ilk = true;                          // Ilk satirin basina [TOP] isareti koymak icin bayrak
    while (curr != nullptr) {
        cout << (ilk ? "[TOP] -> " : "         ")                      // Ilk satirda [TOP], digerlerinde hizalama boslugu
             << "[#" << curr->islemNo << "] " << curr->aciklama << endl;
        ilk = false;                          // Ilk satir bitti
        curr = curr->next;                    // Bir alttaki kayda in
    }
}

// ---------------------------------------------------------------------------
// oduncSirasinaEkle: QUEUE ENQUEUE. Ogrenciyi kuyrugun SONUNA ekler. O(1).
// rear isaretcisi sayesinde kuyruk gezilmeden ekleme yapilir.
// Ekleme ayrica islem gecmisi yiginina da kaydedilir.
// ---------------------------------------------------------------------------
void oduncSirasinaEkle(const string& ogrenciNo, const string& ogrenciAdi, const string& kitapAdi) {
    QueueNode* yeni = new QueueNode{ogrenciNo, ogrenciAdi, kitapAdi, nullptr};   // Yeni dugum sona gidecegi icin next = nullptr
    if (queueRear == nullptr) {               // Kuyruk bos mu?
        queueFront = queueRear = yeni;        // Tek kisi hem bas hem son
    } else {
        queueRear->next = yeni;               // Eski son kisinin arkasina bagla
        queueRear = yeni;                     // Yeni kisi artik kuyrugun sonu
    }
    islemGecmisineEkle("Kuyruga ogrenci eklendi: " + ogrenciAdi + " (" + ogrenciNo + ") - Kitap: " + kitapAdi);  // Yigina Push
}

// ---------------------------------------------------------------------------
// siradakiOgrenciyeHizmetVer: QUEUE DEQUEUE. Kuyrugun BASINDAKI ogrenciye hizmet
// verir ve kaydi kuyruktan cikarir (FIFO: ilk gelen ilk cikar). O(1).
// ---------------------------------------------------------------------------
bool siradakiOgrenciyeHizmetVer() {
    if (queueFront == nullptr) {              // Bos kuyruktan Dequeue yapilamaz
        cout << "[UYARI] Bekleyen ogrenci kuyrugu bos! Hizmet verilecek ogrenci yok." << endl;
        return false;
    }

    QueueNode* hizmetAlan = queueFront;       // Hizmet alacak (kuyruktan cikacak) dugum
    cout << "[DEQUEUE] Siradaki ogrenciye kitap teslim edildi:" << endl;
    cout << "  Ogrenci No : " << hizmetAlan->ogrenciNo << endl;
    cout << "  Ad Soyad   : " << hizmetAlan->ogrenciAdi << endl;
    cout << "  Kitap      : " << hizmetAlan->talepEdilenKitap << endl;

    queueFront = queueFront->next;            // Kuyrugun basi bir sonraki ogrenciye kayar
    if (queueFront == nullptr) {              // Kuyruk tamamen bosaldiysa
        queueRear = nullptr;                  // rear'i de sifirla; yoksa silinmis dugumu gosteren asili isaretci kalir
    }

    // Islemi yigina kaydet (silmeden ONCE, cunku hizmetAlan'in alanlarina hala ihtiyac var)
    islemGecmisineEkle("Kuyruktan hizmet verildi: " + hizmetAlan->ogrenciAdi +
                        " (" + hizmetAlan->ogrenciNo + ") -> " + hizmetAlan->talepEdilenKitap);
    delete hizmetAlan;                        // Kuyruktan cikan dugumun bellegini serbest birak
    return true;
}

// ---------------------------------------------------------------------------
// bekleyenKuyruguListele: Kuyruktaki ogrencileri FIFO sirasiyla (en cok bekleyen en ustte) yazdirir.
// ---------------------------------------------------------------------------
void bekleyenKuyruguListele() {
    if (queueFront == nullptr) {              // Bos kuyruk kontrolu
        cout << "[BILGI] Odunc kitap bekleme kuyrugu su anda bos." << endl;
        return;
    }

    cout << "\n--- ODUNC KITAP BEKLEME KUYRUGU (QUEUE - FIFO) ---" << endl;
    cout << left << setw(6) << "Sira"
         << setw(14) << "Ogrenci No"
         << setw(22) << "Ad Soyad"
         << "Talep Edilen Kitap" << endl;
    cout << string(72, '-') << endl;          // Ayirici cizgi

    QueueNode* curr = queueFront;             // Gezinti kuyrugun basindan baslar
    int sira = 1;                             // Kuyruktaki sira numarasi (1 = siradaki ilk kisi)
    while (curr != nullptr) {
        cout << left << setw(6) << sira++     // sira++ : once yazdir, sonra arttir
             << setw(14) << curr->ogrenciNo
             << setw(22) << curr->ogrenciAdi
             << curr->talepEdilenKitap << endl;
        curr = curr->next;                    // Kuyrukta bir arkadakine gec
    }
}

// ---------------------------------------------------------------------------
// modul2OrnekVeriYukle: Test icin bir yigin kaydi ve 3 ogrenciyi kuyruga ekler.
// ---------------------------------------------------------------------------
void modul2OrnekVeriYukle() {
    islemGecmisineEkle("Sistem baslatildi ve kutuphane oturumu acildi.");   // Ilk yigin kaydi
    oduncSirasinaEkle("20250101", "Emre Yildiz", "Veri Yapilari ve Algoritmalar");      // 1. sirada
    oduncSirasinaEkle("20250114", "Merve Celik", "Isletim Sistemleri Temelleri");       // 2. sirada
    oduncSirasinaEkle("20250129", "Burak Ozturk", "C++ ile Nesne Tabanli Programlama"); // 3. sirada
}

// ---------------------------------------------------------------------------
// modul2Temizle: Program kapanirken yigin ve kuyruktaki TUM dugumleri delete eder.
// ---------------------------------------------------------------------------
void modul2Temizle() {
    while (stackTop != nullptr) {             // Yigin bosalana kadar
        StackNode* silinecek = stackTop;      // Tepeyi sakla
        stackTop = stackTop->next;            // Tepeyi alta indir
        delete silinecek;                     // Eski tepeyi sil
    }

    while (queueFront != nullptr) {           // Kuyruk bosalana kadar
        QueueNode* silinecek = queueFront;    // Bastaki dugumu sakla
        queueFront = queueFront->next;        // Basi bir sonrakine kaydir
        delete silinecek;                     // Eski basi sil
    }
    queueRear = nullptr;                      // Kuyruk bosaldi; rear'i da sifirla
}

// ---------------------------------------------------------------------------
// modul2Menu: Modul 2 alt menusu. Kullanici 0 secene kadar calisir.
// ---------------------------------------------------------------------------
void modul2Menu() {
    int secim = -1;                           // Menu secimi
    while (secim != 0) {
        cout << "\n=======================================================" << endl;
        cout << "[MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)]" << endl;
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue Enqueue)" << endl;
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue Dequeue)" << endl;
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)" << endl;
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack LIFO)" << endl;
        cout << "5. En Son Yapilan Islemi Gor (Stack Peek/Top)" << endl;
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack Pop/Undo)" << endl;
        cout << "7. Yigina Islem Notu Ekle (Stack Push)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {                                         // --- Enqueue ---
            string ogrNo = satirOku("Ogrenci Numarasi: ");        // Ogrenci bilgilerini al
            while (!sadeceRakamMi(ogrNo)) {                       // Ogrenci numarasi yalnizca rakamlardan olusmali
                cout << "[HATA] Ogrenci numarasi sadece rakamlardan olusmalidir!" << endl;
                ogrNo = satirOku("Ogrenci Numarasi: ");           // Gecerli olana kadar tekrar sor
            }
            string ogrAd = satirOku("Ogrenci Ad-Soyad: ");
            string kitap = satirOku("Talep Edilen Kitap Adi: ");
            oduncSirasinaEkle(ogrNo, ogrAd, kitap);               // Kuyrugun sonuna ekle
            cout << "[+] Ogrenci odunc bekleme kuyruguna eklendi." << endl;
        } else if (secim == 2) {                                  // --- Dequeue ---
            siradakiOgrenciyeHizmetVer();
        } else if (secim == 3) {                                  // --- Kuyruk listele (FIFO) ---
            bekleyenKuyruguListele();
        } else if (secim == 4) {                                  // --- Yigin listele (LIFO) ---
            islemGecmisiniListele();
        } else if (secim == 5) {                                  // --- Peek / Top ---
            enSonIslemiGor();
        } else if (secim == 6) {                                  // --- Pop / Undo (yalnizca KAYDI yigindan cikarir; yapilan islemi geri almaz) ---
            sonIslemiGeriAl();
        } else if (secim == 7) {                                  // --- Push: elle islem notu ekle ---
            string not_ = satirOku("Yigina eklenecek islem notu: ");   // Kullanicidan aciklama al
            islemGecmisineEkle("Elle eklenen not: " + not_);           // Push: yigin tepesine ekle
            cout << "[PUSH] Kayit yigina eklendi." << endl;
        } else if (secim == 0) {                                  // --- Ana menuye don ---
            cout << "Ana menuye donuluyor..." << endl;
        } else {                                                  // --- Gecersiz secim ---
            cout << "[HATA] Gecersiz secim! Lutfen 0-7 arasinda bir deger giriniz." << endl;
        }
    }
}
