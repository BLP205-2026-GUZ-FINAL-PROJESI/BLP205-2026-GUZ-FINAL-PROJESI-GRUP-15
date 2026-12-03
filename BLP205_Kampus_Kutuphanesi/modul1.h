#ifndef MODUL1_H   // Header guard: ayni dosyanin tekrar include edilmesini engeller
#define MODUL1_H

#include <string>      // string sinifi icin
#include "ortak.h"     // KitapBilgi yapisi ve tamSayiOku/satirOku yardimci fonksiyonlari icin

using namespace std;

// ---------------------------------------------------------------------------
// KitapNode: CIFT YONLU DOGRUSAL bagli listenin dugumu (Kitap Katalogu).
// Her dugum hem sonrakini (next) hem oncekini (prev) gosterir; bu sayede liste
// hem bastan sona hem sondan basa gezilebilir.
// ---------------------------------------------------------------------------
struct KitapNode {
    int kitapID;          // Kitap kimlik numarasi (katalogda benzersiz olmali)
    string kitapAdi;      // Kitap adi
    string yazarAdi;      // Yazar adi
    int sayfaSayisi;      // Sayfa sayisi
    KitapNode* prev;      // Bir onceki dugumun adresi (ilk dugumde nullptr)
    KitapNode* next;      // Bir sonraki dugumun adresi (son dugumde nullptr)
};

// ---------------------------------------------------------------------------
// DuyuruNode: TEK YONLU DAIRESEL bagli listenin dugumu (Duyuru Panosu).
// Son dugumun next'i nullptr degil, ilk dugumu (head) gosterir; liste bir halka olusturur.
// ---------------------------------------------------------------------------
struct DuyuruNode {
    int duyuruID;         // Duyuru kimlik numarasi
    string baslik;        // Duyuru basligi
    string icerik;        // Duyuru metni
    DuyuruNode* next;     // Sonraki dugum (sonuncuda bu deger head'i gosterir)
};

// --- Kitap katalogu islemleri (cift yonlu dogrusal bagli liste) ---
bool katalogBosMu();                                                                                 // Katalogda hic kitap yok mu?
bool kitapVarMi(int kitapID);                                                                        // ID katalogda var mi? (benzersizlik kontrolu)
bool kitapBasaEkle(int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi);    // Listenin basina ekle
bool kitapSonaEkle(int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi);    // Listenin sonuna ekle
bool kitapArayaEkle(int hedefID, int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi); // hedefID'li kitabin oncesine ekle
bool kitapSil(int hedefID, string& silinenBilgi);   // ID'ye gore sil; silinen kitabin ozetini silinenBilgi'ye yazar
void kitaplariIleriListele();                       // head'den baslayip next ile yazdir
void kitaplariGeriListele();                        // tail'den baslayip prev ile yazdir
void katalogAnalizi(int sayfaEsigi);                // Toplam, ortalama, min, max ve esik ustu kitaplar

// --- Duyuru panosu islemleri (tek yonlu dairesel bagli liste) ---
bool duyuruEkle(int duyuruID, const string& baslik, const string& icerik);  // Listenin sonuna duyuru ekler
void duyurulariListele();                                                    // Bir tam tur yazdirir

// --- Dosya islemleri (ofstream ve ifstream) ---
bool katalogDosyayaYaz(const string& dosyaAdi);     // Katalogu '|' ayiracli metin dosyasina yazar
bool katalogDosyadanOku(const string& dosyaAdi);    // Dosyadaki satirlari okuyup ekranda gosterir

// --- Modul 3 icin: bagli listedeki kitaplari dinamik diziye kopyalar ---
// Dizi parametresi isaretci referansidir (*&), cunku fonksiyon dizinin adresini cagirana geri verir.
// Cagiran taraf isi bitince delete[] ile diziyi serbest birakmalidir.
void katalogDiziyeAktar(KitapBilgi*& dizi, int& elemanSayisi);

// --- Ornek veri yukleme ve dinamik bellek temizleme ---
void modul1OrnekVeriYukle();   // Program basinda test icin kitap ve duyuru ekler
void modul1Temizle();          // Cikista tum dugumleri delete ile serbest birakir

// --- Modul 1 alt menusu ---
void modul1Menu();

#endif // MODUL1_H
