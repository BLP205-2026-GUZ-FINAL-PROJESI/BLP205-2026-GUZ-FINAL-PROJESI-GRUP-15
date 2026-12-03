#ifndef MODUL2_H   // Header guard: cift include korumasi
#define MODUL2_H

#include <string>      // string sinifi icin

using namespace std;

// ---------------------------------------------------------------------------
// StackNode: Bagli liste tabanli YIGIN (Stack) dugumu - Islem Gecmisi.
// Yigin LIFO (Last In First Out = Son Giren Ilk Cikar) calisir.
// Yeni dugum her zaman listenin BASINA (tepe / top) eklenir ve oradan cikarilir.
// ---------------------------------------------------------------------------
struct StackNode {
    int islemNo;          // Islemin sira numarasi (kayit sirasini gostermek icin)
    string aciklama;      // Islemin metin aciklamasi
    StackNode* next;      // Yiginda bu dugumun ALTINDAKI dugum
};

// ---------------------------------------------------------------------------
// QueueNode: Bagli liste tabanli KUYRUK (Queue) dugumu - Odunc Bekleme Sirasi.
// Kuyruk FIFO (First In First Out = Ilk Giren Ilk Cikar) calisir.
// Yeni dugum SONA eklenir (rear), hizmet BASTAN (front) verilir.
// ---------------------------------------------------------------------------
struct QueueNode {
    string ogrenciNo;          // Ogrenci numarasi
    string ogrenciAdi;         // Ogrencinin ad-soyadi
    string talepEdilenKitap;   // Odunc istedigi kitabin adi
    QueueNode* next;           // Kuyrukta bu ogrencinin ARKASINDAKI dugum
};

// --- Yigin (Stack) islemleri ---
void islemGecmisineEkle(const string& aciklama); // Push: yigina yeni kayit ekler
bool sonIslemiGeriAl();                           // Pop: en ustteki kaydi cikarir
void enSonIslemiGor();                            // Peek / Top: en ustteki kaydi silmeden gosterir
void islemGecmisiniListele();                     // Yigini tepeden tabana (LIFO) listeler

// --- Kuyruk (Queue) islemleri ---
void oduncSirasinaEkle(const string& ogrenciNo, const string& ogrenciAdi, const string& kitapAdi); // Enqueue: sona ekle
bool siradakiOgrenciyeHizmetVer();                                                                 // Dequeue: bastakini cikar
void bekleyenKuyruguListele();                                                                     // FIFO sirasiyla listele

// --- Ornek veri yukleme ve dinamik bellek temizleme ---
void modul2OrnekVeriYukle();   // Test icin ornek yigin ve kuyruk kayitlari yukler
void modul2Temizle();          // Cikista yigin ve kuyruktaki tum dugumleri delete eder

// --- Modul 2 alt menusu ---
void modul2Menu();

#endif // MODUL2_H
