#ifndef ORTAK_H   // Header guard: bu dosya birden fazla kez include edilirse tekrar tanimlama hatasi olmasin
#define ORTAK_H   // Guard makrosunu tanimla; ikinci include'da yukaridaki #ifndef yanlis olur ve dosya atlanir

#include <iostream>  // cin, cout, endl gibi konsol giris/cikis islemleri icin
#include <string>    // string sinifi (metin tutmak icin)
#include <limits>    // numeric_limits: cin tamponunu temizlerken en buyuk deger lazim

using namespace std; // std:: yazmadan cout, string vb. kullanabilmek icin

// ---------------------------------------------------------------------------
// KitapBilgi: Moduller arasi veri tasimak icin kullanilan sade kitap yapisi.
// Modul 1'deki bagli liste dugumu (KitapNode) prev/next isaretcileri tasir;
// Modul 3 ise isaretcisiz, duz bir DIZI istedigi icin bu yapi kullanilir.
// Ornek akis: Modul 1 bagli liste -> katalogDiziyeAktar -> Modul 3 dizisi
// ---------------------------------------------------------------------------
struct KitapBilgi {
    int kitapID;       // Kitabin benzersiz kimlik numarasi
    string kitapAdi;   // Kitabin adi
    string yazarAdi;   // Kitabin yazari
    int sayfaSayisi;   // Kitabin sayfa sayisi (Bubble/Insertion Sort bu alana gore siralar)
};

// ---------------------------------------------------------------------------
// tamSayiOku: Kullanicidan GUVENLI sekilde tam sayi okur.
// Kullanici harf yazarsa program cokmez; gecerli sayi girilene kadar tekrar sorar.
// inline: Fonksiyon header icinde tanimli oldugu icin, birden fazla .cpp dosyasina
// dahil edilince "multiple definition" (cift tanim) hatasi vermesin diye kullanilir.
// ---------------------------------------------------------------------------
inline int tamSayiOku(const string& mesaj) {
    int deger;                                   // Kullanicidan okunacak sayinin saklanacagi degisken
    while (true) {                               // Gecerli giris gelene kadar sonsuz dongu
        cout << mesaj;                           // Kullaniciya soru/mesaj yazdir (ornek: "Seciminiz: ")
        if (cin >> deger) {                      // Okuma basariliysa (sayi girildiyse) blok calisir
            // Sayidan sonra tamponda kalan Enter ('\n') ve fazlalik karakterleri at;
            // aksi halde sonraki getline() bos satir okur
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;                        // Gecerli sayiyi cagiran fonksiyona dondur
        }
        if (cin.eof()) {                         // Girdi akisi kapandiysa (Ctrl+Z / Ctrl+D / dosya sonu) tekrar sormak sonsuz donguye yol acar
            cout << endl << "[BILGI] Girdi akisi kapandi, 0 (cikis/geri) secimi varsayiliyor." << endl;
            return 0;                            // 0 donersek menuler "geri/cikis" yapar ve program temiz kapanir (delete'ler calisir)
        }
        cout << "[HATA] Gecersiz giris! Lutfen tam sayi giriniz." << endl;  // Sayi degilse uyari ver
        cin.clear();                             // cin'in hata bayragini (failbit) temizle, yoksa okuma devam etmez
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Hatali girilen satiri tampondan at
    }
}

// ---------------------------------------------------------------------------
// satirOku: Kullanicidan BOS OLMAYAN bir metin satiri okur (bosluk iceren
// kitap adi veya ad-soyad icin getline kullanilir).
// ---------------------------------------------------------------------------
inline string satirOku(const string& mesaj) {
    string metin;                                // Okunan satirin saklanacagi degisken
    while (true) {                               // Bos olmayan bir metin gelene kadar tekrarla
        cout << mesaj;                           // Kullaniciya soruyu yazdir
        if (!getline(cin, metin)) {              // Okuma basarisizsa girdi akisi kapanmistir (EOF)
            cout << endl << "[BILGI] Girdi akisi kapandi." << endl;
            return "-";                          // Sonsuz donguyu onlemek icin yer tutucu dondur; sonraki tamSayiOku 0 dondurup menuyu kapatir
        }
        if (metin.find('|') != string::npos) {   // '|' dosya ayiraci oldugu icin metinlerde yasak (dosya formati bozulmasin)
            cout << "[HATA] '|' karakteri kullanilamaz (dosya ayiraci). Lutfen tekrar giriniz." << endl;
            continue;                            // Ayni soruyu tekrar sor
        }
        if (!metin.empty()) {                    // Metin bos degilse gecerli kabul et
            return metin;                        // Metni cagiran fonksiyona dondur
        }
        cout << "[HATA] Bu alan bos birakilamaz! Lutfen tekrar giriniz." << endl;  // Bos girildiyse uyar
    }
}

// ---------------------------------------------------------------------------
// sadeceRakamMi: Metnin bos olmadigini ve yalnizca 0-9 rakamlarindan olustugunu kontrol eder.
// Ogrenci numarasi gibi sayisal olmasi gereken ama string tutulan alanlar icin kullanilir.
// ---------------------------------------------------------------------------
inline bool sadeceRakamMi(const string& metin) {
    if (metin.empty()) return false;             // Bos metin gecersiz
    for (size_t i = 0; i < metin.size(); i++) {  // Her karakteri kontrol et
        if (metin[i] < '0' || metin[i] > '9') {  // Rakam araligi disindaysa
            return false;                        // Gecersiz
        }
    }
    return true;                                 // Hepsi rakam
}

#endif // ORTAK_H  // Header guard bitisi
