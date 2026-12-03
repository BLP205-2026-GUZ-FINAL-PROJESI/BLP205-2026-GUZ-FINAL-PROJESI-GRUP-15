#include "modul1.h"     // Bu dosyanin kendi baslik dosyasi (struct ve fonksiyon bildirimleri)
#include "modul2.h"     // islemGecmisineEkle(): menu islemlerini Modul 2 yiginina kaydetmek icin
#include <iostream>     // cout / endl
#include <fstream>      // ofstream (dosyaya yazma) ve ifstream (dosyadan okuma)
#include <sstream>      // stringstream: bir satiri '|' ile parcalara ayirmak icin
#include <iomanip>      // setw, setprecision, left, right: tablo hizalama ve ondalik bicimleme

using namespace std;

// Cift yonlu dogrusal bagli listenin ilk (head) ve son (tail) dugum isaretcileri.
// static: bu degiskenler sadece bu .cpp dosyasinda gorunur (disaridan dogrudan degistirilemez).
static KitapNode* kitapHead = nullptr;    // Listenin ilk dugumu; liste bossa nullptr
static KitapNode* kitapTail = nullptr;    // Listenin son dugumu; liste bossa nullptr

// Tek yonlu dairesel bagli listenin baslangic isaretcisi (duyuru panosu)
static DuyuruNode* duyuruHead = nullptr;  // Duyuru yoksa nullptr

// ---------------------------------------------------------------------------
// katalogBosMu: Katalogda hic kitap yoksa true doner. Menu, bos listede gereksiz
// veri sormadan once kullaniciyi uyarmak icin bunu kullanir. O(1).
// ---------------------------------------------------------------------------
bool katalogBosMu() {
    return kitapHead == nullptr;              // Head nullptr ise liste bostur
}

// ---------------------------------------------------------------------------
// kitapVarMi: Verilen ID'ye sahip kitap katalogda var mi?
// Ekleme islemlerinde ayni ID'nin ikinci kez girilmesini engellemek icin kullanilir.
// Zaman karmasikligi: O(n) (listeyi bastan sona gezer).
// ---------------------------------------------------------------------------
bool kitapVarMi(int kitapID) {
    KitapNode* curr = kitapHead;              // Gezinti isaretcisi listenin basindan baslar
    while (curr != nullptr) {                 // Liste sonuna (nullptr) gelene kadar devam et
        if (curr->kitapID == kitapID) {       // Su anki dugumun ID'si aranan ID mi?
            return true;                      // Evet: kitap mevcut
        }
        curr = curr->next;                    // Hayir: bir sonraki dugume ilerle
    }
    return false;                             // Tum liste gezildi, bulunamadi
}

// ---------------------------------------------------------------------------
// kitapBasaEkle: Listenin BASINA yeni kitap dugumu ekler. O(1).
// Basarili olursa true, hatali girdi/yinelenen ID varsa false doner.
// ---------------------------------------------------------------------------
bool kitapBasaEkle(int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi) {
    if (kitapID <= 0 || sayfaSayisi <= 0) {                                    // ID ve sayfa sayisi pozitif olmali
        cout << "[HATA] Kitap ID ve sayfa sayisi pozitif olmalidir." << endl;
        return false;                                                          // Hatali girdi: ekleme yapma
    }
    if (kitapVarMi(kitapID)) {                                                 // Ayni ID zaten var mi?
        cout << "[HATA] ID " << kitapID << " zaten katalogda mevcut!" << endl;
        return false;                                                          // Yinelenen ID: ekleme yapma
    }

    // new ile heap'te yeni dugum olustur. Sirayla: ID, ad, yazar, sayfa, prev=nullptr, next=nullptr
    KitapNode* yeni = new KitapNode{kitapID, kitapAdi, yazarAdi, sayfaSayisi, nullptr, nullptr};
    if (kitapHead == nullptr) {               // Liste bos mu?
        kitapHead = kitapTail = yeni;         // Tek dugum hem bas hem son olur
    } else {                                  // Liste dolu
        yeni->next = kitapHead;               // Yeni dugum eski ilk dugumu gostersin
        kitapHead->prev = yeni;               // Eski ilk dugumun prev'i yeni dugumu gostersin (cift yonlu baglanti)
        kitapHead = yeni;                     // Yeni dugum artik listenin basi
    }
    return true;                              // Ekleme basarili
}

// ---------------------------------------------------------------------------
// kitapSonaEkle: Listenin SONUNA yeni kitap dugumu ekler. Tail isaretcisi
// sayesinde listeyi gezmeden O(1) surede eklenir.
// ---------------------------------------------------------------------------
bool kitapSonaEkle(int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi) {
    if (kitapID <= 0 || sayfaSayisi <= 0) {                                    // Girdi dogrulama
        cout << "[HATA] Kitap ID ve sayfa sayisi pozitif olmalidir." << endl;
        return false;
    }
    if (kitapVarMi(kitapID)) {                                                 // Benzersiz ID kontrolu
        cout << "[HATA] ID " << kitapID << " zaten katalogda mevcut!" << endl;
        return false;
    }

    KitapNode* yeni = new KitapNode{kitapID, kitapAdi, yazarAdi, sayfaSayisi, nullptr, nullptr};  // Yeni dugum
    if (kitapTail == nullptr) {               // Liste bos mu?
        kitapHead = kitapTail = yeni;         // Tek dugum hem bas hem son
    } else {
        yeni->prev = kitapTail;               // Yeni dugumun oncesi eski son dugum olsun
        kitapTail->next = yeni;               // Eski son dugumun sonrasi yeni dugum olsun
        kitapTail = yeni;                     // Yeni dugum artik listenin sonu
    }
    return true;
}

// ---------------------------------------------------------------------------
// kitapArayaEkle: hedefID'ye sahip kitabin hemen ONCESINE yeni kitap ekler.
// Once hedef dugum aranir (O(n)), sonra isaretciler duzenlenir (O(1)).
// ---------------------------------------------------------------------------
bool kitapArayaEkle(int hedefID, int kitapID, const string& kitapAdi, const string& yazarAdi, int sayfaSayisi) {
    if (kitapHead == nullptr) {               // Katalog bossa hedef olamaz
        cout << "[UYARI] Katalog bos oldugu icin hedef ID bulunamadi." << endl;
        return false;
    }
    if (kitapID <= 0 || sayfaSayisi <= 0) {   // Yeni kitabin verileri gecerli mi?
        cout << "[HATA] Kitap ID ve sayfa sayisi pozitif olmalidir." << endl;
        return false;
    }
    if (kitapVarMi(kitapID)) {                // Eklenecek ID zaten var mi?
        cout << "[HATA] Eklenecek kitap ID (" << kitapID << ") zaten mevcut!" << endl;
        return false;
    }

    KitapNode* hedef = kitapHead;             // Hedef dugumu aramak icin bastan basla
    while (hedef != nullptr && hedef->kitapID != hedefID) {   // ID eslesene veya liste bitene kadar ilerle
        hedef = hedef->next;
    }

    if (hedef == nullptr) {                   // Liste bitti, hedef ID yok
        cout << "[HATA] Hedef kitap ID (" << hedefID << ") katalogda bulunamadi!" << endl;
        return false;
    }

    if (hedef == kitapHead) {                 // Hedef ilk dugumse "oncesine ekleme" = basa ekleme
        return kitapBasaEkle(kitapID, kitapAdi, yazarAdi, sayfaSayisi);   // Hazir fonksiyonu yeniden kullan
    }

    // Ara ekleme: yeni dugumun prev'i hedefin eski oncesi, next'i hedef olur
    KitapNode* yeni = new KitapNode{kitapID, kitapAdi, yazarAdi, sayfaSayisi, hedef->prev, hedef};
    hedef->prev->next = yeni;                 // Hedefin eski oncesi artik yeniyi gostersin (ileri baglanti)
    hedef->prev = yeni;                       // Hedef artik geriye dogru yeniyi gostersin (geri baglanti)
    return true;
}

// ---------------------------------------------------------------------------
// kitapSil: ID'ye gore dugumu listeden cikarir ve delete ile bellegi serbest birakir.
// Dort durum vardir: tek dugum, ilk dugum, son dugum, ortadaki dugum.
// silinenBilgi: silinen kitabin ozetini cagirana geri vermek icin referans parametre.
// ---------------------------------------------------------------------------
bool kitapSil(int hedefID, string& silinenBilgi) {
    if (kitapHead == nullptr) {               // Bos listeden silinemez
        cout << "[UYARI] Katalog bos, silinecek kitap yok." << endl;
        return false;
    }

    KitapNode* curr = kitapHead;              // Silinecek dugumu bulmak icin gezinti
    while (curr != nullptr && curr->kitapID != hedefID) {
        curr = curr->next;
    }

    if (curr == nullptr) {                    // ID listede yok
        cout << "[HATA] Silinecek kitap ID (" << hedefID << ") bulunamadi!" << endl;
        return false;
    }

    // Dugum silinmeden ONCE bilgisini kaydet (silindikten sonra erisim gecersiz olur)
    silinenBilgi = "ID " + to_string(curr->kitapID) + " - " + curr->kitapAdi;

    if (curr == kitapHead && curr == kitapTail) {          // Durum 1: listedeki TEK dugum
        kitapHead = kitapTail = nullptr;                   // Liste bos hale gelir
    } else if (curr == kitapHead) {                        // Durum 2: ILK dugum
        kitapHead = kitapHead->next;                       // Head ikinci dugume kayar
        kitapHead->prev = nullptr;                         // Yeni ilk dugumun oncesi olmaz
    } else if (curr == kitapTail) {                        // Durum 3: SON dugum
        kitapTail = kitapTail->prev;                       // Tail sondan bir onceki dugume kayar
        kitapTail->next = nullptr;                         // Yeni son dugumun sonrasi olmaz
    } else {                                               // Durum 4: ORTADAKI dugum
        curr->prev->next = curr->next;                     // Oncesi dogrudan sonrasini gostersin
        curr->next->prev = curr->prev;                     // Sonrasi dogrudan oncesini gostersin
    }

    delete curr;                              // Dugumun heap bellegini serbest birak (bellek sizintisi olmasin)
    return true;
}

// ---------------------------------------------------------------------------
// kitaplariIleriListele: head'den baslayip next baglantisiyla bastan sona yazdirir.
// ---------------------------------------------------------------------------
void kitaplariIleriListele() {
    if (kitapHead == nullptr) {               // Bos liste kontrolu: hata vermeden bilgi mesaji
        cout << "[BILGI] Katalog su anda bos." << endl;
        return;
    }

    cout << "\n--- KITAP KATALOGU (BASTAN SONA - NEXT) ---" << endl;
    // Tablo basligi: left = sola hizala, right = saga hizala, setw(n) = n karakter genislik ayir
    cout << left << setw(8) << "ID"
         << setw(34) << "Kitap Adi"
         << setw(24) << "Yazar Adi"
         << right << setw(8) << "Sayfa" << endl;
    cout << string(74, '-') << endl;          // 74 adet '-' karakterinden olusan ayirici cizgi

    KitapNode* curr = kitapHead;              // Gezinti head'den baslar
    while (curr != nullptr) {                 // Son dugumun next'i nullptr oldugu icin dongu biter
        cout << left << setw(8) << curr->kitapID
             << setw(34) << curr->kitapAdi
             << setw(24) << curr->yazarAdi
             << right << setw(8) << curr->sayfaSayisi << endl;
        curr = curr->next;                    // Ileri yonde bir sonraki dugume gec
    }
}

// ---------------------------------------------------------------------------
// kitaplariGeriListele: tail'den baslayip prev baglantisiyla sondan basa yazdirir.
// Cift yonlu listenin avantaji: ters sira icin ekstra veri yapisi gerekmez.
// ---------------------------------------------------------------------------
void kitaplariGeriListele() {
    if (kitapTail == nullptr) {               // Bos liste kontrolu
        cout << "[BILGI] Katalog su anda bos." << endl;
        return;
    }

    cout << "\n--- KITAP KATALOGU (SONDAN BASA - PREV) ---" << endl;
    cout << left << setw(8) << "ID"
         << setw(34) << "Kitap Adi"
         << setw(24) << "Yazar Adi"
         << right << setw(8) << "Sayfa" << endl;
    cout << string(74, '-') << endl;

    KitapNode* curr = kitapTail;              // Gezinti tail'den (son dugum) baslar
    while (curr != nullptr) {                 // Ilk dugumun prev'i nullptr oldugu icin dongu biter
        cout << left << setw(8) << curr->kitapID
             << setw(34) << curr->kitapAdi
             << setw(24) << curr->yazarAdi
             << right << setw(8) << curr->sayfaSayisi << endl;
        curr = curr->prev;                    // Geri yonde bir onceki dugume gec
    }
}

// ---------------------------------------------------------------------------
// katalogAnalizi: Katalogun istatistiklerini hesaplar ve sayfaEsigi'ni asan kitaplari listeler.
// Tek geciste toplam kitap, toplam sayfa, en az ve en cok sayfali kitap bulunur.
// ---------------------------------------------------------------------------
void katalogAnalizi(int sayfaEsigi) {
    if (kitapHead == nullptr) {               // Bos katalogda bolme hatasi olmasin diye erken cik
        cout << "[BILGI] Analiz yapilacak kitap bulunamadi (katalog bos)." << endl;
        return;
    }

    int toplamKitap = 0;                      // Kitap sayaci
    long long toplamSayfa = 0;                // Sayfa toplami (cok kitapta tasmasin diye long long)
    KitapNode* minKitap = kitapHead;          // En az sayfali kitabi tutar; ilk kitapla baslar
    KitapNode* maxKitap = kitapHead;          // En cok sayfali kitabi tutar; ilk kitapla baslar

    KitapNode* curr = kitapHead;              // Gezinti isaretcisi
    while (curr != nullptr) {
        toplamKitap++;                                        // Her dugumde sayaci arttir
        toplamSayfa += curr->sayfaSayisi;                     // Sayfa sayisini toplama ekle
        if (curr->sayfaSayisi < minKitap->sayfaSayisi) {      // Daha az sayfali kitap bulundu mu?
            minKitap = curr;                                  // Minimum guncelle
        }
        if (curr->sayfaSayisi > maxKitap->sayfaSayisi) {      // Daha cok sayfali kitap bulundu mu?
            maxKitap = curr;                                  // Maksimum guncelle
        }
        curr = curr->next;                                    // Sonraki dugum
    }

    // Ortalama icin ondalikli bolme: static_cast<double> yapilmazsa tam sayi bolmesi yapilir ve virgulden sonrasi kaybolur
    double ortalamaSayfa = static_cast<double>(toplamSayfa) / toplamKitap;

    cout << "\n--- KATALOG ISTATISTIK ANALIZI ---" << endl;
    cout << "Toplam Kitap Sayisi   : " << toplamKitap << endl;
    cout << "Toplam Sayfa Sayisi   : " << toplamSayfa << endl;
    // fixed + setprecision(2): sayiyi sabit ondalik gosterimde ve virgulden sonra 2 basamakla yazdir
    cout << "Ortalama Sayfa Sayisi : " << fixed << setprecision(2) << ortalamaSayfa << endl;
    cout << "En Az Sayfali Kitap   : " << minKitap->kitapAdi
         << " (ID: " << minKitap->kitapID << ", " << minKitap->sayfaSayisi << " sayfa)" << endl;
    cout << "En Cok Sayfali Kitap  : " << maxKitap->kitapAdi
         << " (ID: " << maxKitap->kitapID << ", " << maxKitap->sayfaSayisi << " sayfa)" << endl;

    cout << "\n--- SAYFA ESIGINI (" << sayfaEsigi << " sayfa) ASAN KITAPLAR ---" << endl;
    int esikUstuSayac = 0;                    // Esigi asan kitap sayisi (hic yoksa mesaj vermek icin)
    curr = kitapHead;                         // Listeyi ikinci kez bastan gez
    while (curr != nullptr) {
        if (curr->sayfaSayisi > sayfaEsigi) { // Kesinlikle esikten buyukse listele
            cout << " * [ID: " << curr->kitapID << "] " << curr->kitapAdi
                 << " - " << curr->yazarAdi << " (" << curr->sayfaSayisi << " sayfa)" << endl;
            esikUstuSayac++;
        }
        curr = curr->next;
    }
    if (esikUstuSayac == 0) {                 // Hic kitap esigi asmadiysa kullaniciyi bilgilendir
        cout << "[BILGI] Belirlenen esigi asan kitap bulunamadi." << endl;
    }
}

// ---------------------------------------------------------------------------
// duyuruEkle: TEK YONLU DAIRESEL listenin SONUNA duyuru ekler.
// Dairesel yapi: son dugumun next'i nullptr degil, head'dir.
// ---------------------------------------------------------------------------
bool duyuruEkle(int duyuruID, const string& baslik, const string& icerik) {
    if (duyuruID <= 0) {                      // ID pozitif olmali
        cout << "[HATA] Duyuru ID pozitif olmalidir." << endl;
        return false;
    }

    if (duyuruHead != nullptr) {              // Liste doluysa yinelenen ID kontrolu yap
        DuyuruNode* kontrol = duyuruHead;     // Kontrol gezintisi head'den baslar
        do {                                  // do-while: ilk dugum de kontrol edilsin (dairesel listede while sorun cikarir)
            if (kontrol->duyuruID == duyuruID) {
                cout << "[HATA] Duyuru ID " << duyuruID << " zaten mevcut!" << endl;
                return false;
            }
            kontrol = kontrol->next;          // Sonraki dugum
        } while (kontrol != duyuruHead);      // Tekrar head'e donunce bir tam tur bitmis olur (sonsuz dongu olmaz)
    }

    DuyuruNode* yeni = new DuyuruNode{duyuruID, baslik, icerik, nullptr};   // Yeni duyuru dugumu
    if (duyuruHead == nullptr) {              // Liste bos: ilk duyuru
        duyuruHead = yeni;                    // Head yeni dugum olur
        yeni->next = duyuruHead;              // Kendi kendini gosterir: tek dugumluk halka
    } else {
        DuyuruNode* son = duyuruHead;         // Son dugumu bulmak icin head'den basla
        while (son->next != duyuruHead) {     // next head'i gosteriyorsa o dugum sondur
            son = son->next;
        }
        son->next = yeni;                     // Eski son dugum yeni dugumu gostersin
        yeni->next = duyuruHead;              // Yeni dugum head'i gostererek halkayi kapatsin
    }
    return true;
}

// ---------------------------------------------------------------------------
// duyurulariListele: Dairesel listede head'den baslayip tekrar head'e donene
// kadar BIR TAM TUR yazdirir.
// ---------------------------------------------------------------------------
void duyurulariListele() {
    if (duyuruHead == nullptr) {              // Bos pano kontrolu
        cout << "[BILGI] Duyuru panosu su anda bos." << endl;
        return;
    }

    cout << "\n--- KAMPUS KUTUPHANESI DUYURU PANOSU (DAIRESEL LISTE - 1 TAM TUR) ---" << endl;
    DuyuruNode* curr = duyuruHead;            // Gezinti head'den baslar
    int turSayaci = 1;                        // Ekranda gosterilen sira numarasi
    do {                                      // do-while: en az bir dugum yazdirilir
        cout << "[" << turSayaci++ << "] Duyuru #" << curr->duyuruID    // turSayaci++ : once yazdir, sonra arttir
             << " | " << curr->baslik << ": " << curr->icerik << endl;
        curr = curr->next;                    // Sonraki dugum (sonuncudan sonra head'e doner)
    } while (curr != duyuruHead);             // Head'e geri donunce tur tamamlanir
    cout << "[BILGI] Liste baslangic dugumune (Duyuru #" << duyuruHead->duyuruID
         << ") geri dondu. Tam tur tamamlandi." << endl;
}

// ---------------------------------------------------------------------------
// katalogDosyayaYaz: Katalogu ofstream ile metin dosyasina yazar.
// Her kitap bir satirdir; alanlar '|' ayiraciyla ayrilir:  ID|Ad|Yazar|Sayfa
// ---------------------------------------------------------------------------
bool katalogDosyayaYaz(const string& dosyaAdi) {
    if (kitapHead == nullptr) {               // Bos katalog icin bos dosya yazmanin anlami yok
        cout << "[UYARI] Katalog bos oldugu icin dosyaya yazilacak kayit yok." << endl;
        return false;
    }

    ofstream dosya(dosyaAdi);                 // Dosyayi yazma modunda ac (varsa uzerine yazar)
    if (!dosya.is_open()) {                   // Acilamadiysa (izin/yol hatasi) kullaniciyi uyar
        cout << "[HATA] Dosya yazma icin acilamadi: " << dosyaAdi << endl;
        return false;
    }

    int yazilan = 0;                          // Dosyaya yazilan kayit sayaci
    KitapNode* curr = kitapHead;              // Listeyi bastan sona gez
    while (curr != nullptr) {
        dosya << curr->kitapID << "|"         // Alan 1: ID, ardindan ayirac
              << curr->kitapAdi << "|"        // Alan 2: kitap adi
              << curr->yazarAdi << "|"        // Alan 3: yazar adi
              << curr->sayfaSayisi << "\n";   // Alan 4: sayfa sayisi, ardindan satir sonu
        yazilan++;
        curr = curr->next;
    }
    dosya.close();                            // Dosyayi kapat (tamponu diske bosaltir)
    cout << "[OK] " << yazilan << " kitap kaydi '" << dosyaAdi << "' dosyasina yazildi." << endl;
    return true;
}

// ---------------------------------------------------------------------------
// katalogDosyadanOku: Dosyayi ifstream ile acip her satiri '|' ayiracina gore
// parcalar ve tablo halinde ekrana yazdirir. (Kayitlari listeye geri yuklemez.)
// ---------------------------------------------------------------------------
bool katalogDosyadanOku(const string& dosyaAdi) {
    ifstream dosya(dosyaAdi);                 // Dosyayi okuma modunda ac
    if (!dosya.is_open()) {                   // Dosya yoksa/acilamadiysa
        cout << "[HATA] Dosya okuma icin acilamadi (once dosyaya yaziniz): " << dosyaAdi << endl;
        return false;
    }

    cout << "\n--- DOSYADAN OKUNAN KATALOG KAYITLARI (" << dosyaAdi << ") ---" << endl;
    cout << left << setw(8) << "ID"
         << setw(34) << "Kitap Adi"
         << setw(24) << "Yazar Adi"
         << right << setw(8) << "Sayfa" << endl;
    cout << string(74, '-') << endl;

    string satir;                             // Dosyadan okunan tek satir
    int okunan = 0;                           // Basariyla ayristirilan kayit sayisi
    while (getline(dosya, satir)) {           // Dosya bitene kadar satir satir oku
        if (satir.empty()) continue;          // Bos satirlari atla

        stringstream ss(satir);               // Satiri parcalamak icin string akisina cevir
        string idStr, ad, yazar, sayfaStr;    // Dort alan icin gecici degiskenler

        // getline(ss, x, '|'): '|' karakterine kadar olan metni x'e alir.
        // Dort alanin dordu de okunabilirse satir gecerli kabul edilir.
        if (getline(ss, idStr, '|') &&
            getline(ss, ad, '|') &&
            getline(ss, yazar, '|') &&
            getline(ss, sayfaStr, '|')) {
            cout << left << setw(8) << idStr
                 << setw(34) << ad
                 << setw(24) << yazar
                 << right << setw(8) << sayfaStr << endl;
            okunan++;
        }
    }
    dosya.close();                            // Dosyayi kapat

    if (okunan == 0) {                        // Dosya var ama icinde gecerli kayit yok
        cout << "[BILGI] Dosyada gecerli kayit bulunamadi." << endl;
    } else {
        cout << "[OK] Toplam " << okunan << " kayit dosyadan basariyla okundu." << endl;
    }
    return true;
}

// ---------------------------------------------------------------------------
// katalogDiziyeAktar: Modul 3 icin bagli listedeki kitaplari dinamik diziye kopyalar.
// Dizi new[] ile olusturulur; cagiran fonksiyon isi bitince delete[] ile silmelidir.
// Katalog bossa dizi = nullptr, elemanSayisi = 0 olarak doner.
// ---------------------------------------------------------------------------
void katalogDiziyeAktar(KitapBilgi*& dizi, int& elemanSayisi) {
    dizi = nullptr;                           // Varsayilan: dizi yok
    elemanSayisi = 0;                         // Varsayilan: 0 eleman

    KitapNode* curr = kitapHead;              // 1. gecis: kac kitap oldugunu say
    while (curr != nullptr) {
        elemanSayisi++;
        curr = curr->next;
    }

    if (elemanSayisi == 0) {                  // Katalog bossa dizi olusturmadan don
        return;
    }

    dizi = new KitapBilgi[elemanSayisi];      // Tam gereken boyutta dinamik dizi ayir
    curr = kitapHead;                         // 2. gecis: verileri diziye kopyala
    int indeks = 0;                           // Dizide yazilacak sira
    while (curr != nullptr) {
        dizi[indeks].kitapID = curr->kitapID;           // Alan alan kopyala (isaretcileri tasimiyoruz)
        dizi[indeks].kitapAdi = curr->kitapAdi;
        dizi[indeks].yazarAdi = curr->yazarAdi;
        dizi[indeks].sayfaSayisi = curr->sayfaSayisi;
        indeks++;
        curr = curr->next;
    }
}

// ---------------------------------------------------------------------------
// modul1OrnekVeriYukle: Test icin 6 kitap ve 3 duyuru ekler.
// ID'ler bilerek karisik sirada verilmistir; boylece siralama algoritmalari anlamli calisir.
// ---------------------------------------------------------------------------
void modul1OrnekVeriYukle() {
    kitapSonaEkle(105, "Veri Yapilari ve Algoritmalar", "Ahmet Yilmaz", 420);
    kitapSonaEkle(102, "C++ ile Nesne Tabanli Programlama", "Zeynep Kaya", 310);
    kitapSonaEkle(108, "Isletim Sistemleri Temelleri", "Mehmet Demir", 560);
    kitapSonaEkle(101, "Ayrik Matematik ve Mantik", "Elif Sahin", 240);
    kitapSonaEkle(104, "Veritabani Yonetim Sistemleri", "Caner Aydin", 385);
    kitapSonaEkle(107, "Bilgisayar Aglarina Giris", "Selin Arslan", 195);

    duyuruEkle(1, "Sinav Haftasi Calisma Saatleri", "Merkez Kutuphane sinav haftasinda 24 saat aciktir.");
    duyuruEkle(2, "Yeni Kaynak Kitaplar", "Bilgisayar Programciligi bolumu icin 50 yeni kitap eklendi.");
    duyuruEkle(3, "Odunc Suresi Hatirlatmasi", "Kitap iade suresi 15 gundur, gecikme olmadan teslim ediniz.");
}

// ---------------------------------------------------------------------------
// modul1Temizle: Program kapanirken new ile olusturulan TUM dugumleri delete eder.
// ---------------------------------------------------------------------------
void modul1Temizle() {
    KitapNode* kCurr = kitapHead;             // Kitap listesini bastan sona gez
    while (kCurr != nullptr) {
        KitapNode* silinecek = kCurr;         // Silinecek dugumu sakla
        kCurr = kCurr->next;                  // ONCE sonrakine ilerle (silinen dugumun next'ine sonradan erisilemez)
        delete silinecek;                     // Simdi dugumu serbest birak
    }
    kitapHead = kitapTail = nullptr;          // Isaretcileri sifirla (asili/dangling isaretci kalmasin)

    if (duyuruHead != nullptr) {              // Duyuru halkasi doluysa temizle
        // Dairesel listede nullptr ile bitis yoktur; head'e geri donene kadar sil
        DuyuruNode* dCurr = duyuruHead->next; // Head'den sonraki dugumden basla
        while (dCurr != duyuruHead) {         // Head'e donene kadar
            DuyuruNode* silinecek = dCurr;
            dCurr = dCurr->next;              // Once ilerle
            delete silinecek;                 // Sonra sil
        }
        delete duyuruHead;                    // Son olarak head dugumunu sil
        duyuruHead = nullptr;                 // Head'i sifirla
    }
}

// ---------------------------------------------------------------------------
// modul1Menu: Modul 1'in alt menusu. Kullanici 0 secene kadar donguyu surdurur.
// Basarili islemler Modul 2'deki islem gecmisi yiginina (Push) kaydedilir.
// ---------------------------------------------------------------------------
void modul1Menu() {
    const string DOSYA_ADI = "kutuphane_katalog.txt";   // Dosya islemlerinde kullanilan sabit dosya adi
    int secim = -1;                                      // Menu secimi

    while (secim != 0) {                                 // 0 secilene kadar menuyu goster
        cout << "\n=======================================================" << endl;
        cout << "[MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI]" << endl;
        cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)" << endl;
        cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)" << endl;
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)" << endl;
        cout << "4. Kitap Sil (ID ile)" << endl;
        cout << "5. Kitaplari Bastan Sona Listele (next ile Ileri)" << endl;
        cout << "6. Kitaplari Sondan Basa Listele (prev ile Ters)" << endl;
        cout << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Filtre)" << endl;
        cout << "8. Dairesel Bagli Liste Duyuru Panosunu Goruntule / Ekle" << endl;
        cout << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = tamSayiOku("Alt Seciminiz: ");           // Guvenli tam sayi okuma

        if (secim == 1) {                                // --- Basa ekle ---
            int id = tamSayiOku("Kitap ID: ");           // Kullanicidan kitap bilgilerini al
            string ad = satirOku("Kitap Adi: ");
            string yazar = satirOku("Yazar Adi: ");
            int sayfa = tamSayiOku("Sayfa Sayisi: ");
            if (kitapBasaEkle(id, ad, yazar, sayfa)) {   // Ekleme basariliysa
                cout << "[+] Kitap basariyla listenin basina eklendi." << endl;
                islemGecmisineEkle("Modul 1: Kitap basa eklendi -> ID " + to_string(id) + " (" + ad + ")");  // Yigina Push
            }
        } else if (secim == 2) {                         // --- Sona ekle ---
            int id = tamSayiOku("Kitap ID: ");
            string ad = satirOku("Kitap Adi: ");
            string yazar = satirOku("Yazar Adi: ");
            int sayfa = tamSayiOku("Sayfa Sayisi: ");
            if (kitapSonaEkle(id, ad, yazar, sayfa)) {
                cout << "[+] Kitap basariyla listenin sonuna eklendi." << endl;
                islemGecmisineEkle("Modul 1: Kitap sona eklendi -> ID " + to_string(id) + " (" + ad + ")");
            }
        } else if (secim == 3) {                         // --- Hedef ID oncesine ekle ---
            if (katalogBosMu()) {                        // Bos listede hedef olamaz: veri sormadan uyar
                cout << "[UYARI] Katalog bos oldugu icin hedef ID bulunamadi. Once kitap ekleyiniz." << endl;
                continue;                                // Menunun basina don
            }
            int hedefID = tamSayiOku("Hangi Kitap ID oncesine eklensin?: ");   // Referans alinacak kitabin ID'si
            int id = tamSayiOku("Yeni Kitap ID: ");
            string ad = satirOku("Yeni Kitap Adi: ");
            string yazar = satirOku("Yeni Yazar Adi: ");
            int sayfa = tamSayiOku("Yeni Sayfa Sayisi: ");
            if (kitapArayaEkle(hedefID, id, ad, yazar, sayfa)) {
                cout << "[+] Kitap basariyla ID " << hedefID << " oncesine eklendi." << endl;
                islemGecmisineEkle("Modul 1: Kitap ID " + to_string(hedefID) + " oncesine eklendi -> ID " + to_string(id));
            }
        } else if (secim == 4) {                         // --- ID ile sil ---
            int hedefID = tamSayiOku("Silinecek Kitap ID: ");
            string silinenBilgi;                         // kitapSil bu degiskene silinen kitabin ozetini yazar
            if (kitapSil(hedefID, silinenBilgi)) {
                cout << "[-] Kitap silindi: " << silinenBilgi << endl;
                islemGecmisineEkle("Modul 1: Kitap silindi -> " + silinenBilgi);
            }
        } else if (secim == 5) {                         // --- Ileri listele ---
            kitaplariIleriListele();
        } else if (secim == 6) {                         // --- Geri listele ---
            kitaplariGeriListele();
        } else if (secim == 7) {                         // --- Katalog analizi ---
            int esik = tamSayiOku("Sayfa esigi giriniz (ornegin 300): ");   // Filtre icin sayfa esigi
            katalogAnalizi(esik);
        } else if (secim == 8) {                         // --- Duyuru panosu ---
            duyurulariListele();                         // Once mevcut duyurularin tam turunu goster
            int alt = tamSayiOku("\nYeni duyuru eklemek icin 1, devam etmek icin 0 giriniz: ");
            if (alt == 1) {                              // Kullanici yeni duyuru eklemek istedi
                int dID = tamSayiOku("Duyuru ID: ");
                string baslik = satirOku("Duyuru Basligi: ");
                string icerik = satirOku("Duyuru Icerigi: ");
                if (duyuruEkle(dID, baslik, icerik)) {
                    cout << "[+] Yeni duyuru dairesel listeye eklendi." << endl;
                    islemGecmisineEkle("Modul 1: Duyuru eklendi -> #" + to_string(dID) + " (" + baslik + ")");
                    duyurulariListele();                 // Guncel listeyi tekrar goster
                }
            }
        } else if (secim == 9) {                         // --- Dosyaya yaz ve oku ---
            if (katalogDosyayaYaz(DOSYA_ADI)) {          // Once yaz; basariliysa
                katalogDosyadanOku(DOSYA_ADI);           // sonra ayni dosyayi oku ve goster
                islemGecmisineEkle("Modul 1: Katalog dosyaya yazildi ve okundu (" + DOSYA_ADI + ")");
            }
        } else if (secim == 0) {                         // --- Ana menuye don ---
            cout << "Ana menuye donuluyor..." << endl;
        } else {                                         // --- Gecersiz secim ---
            cout << "[HATA] Gecersiz secim! Lutfen 0-9 arasinda bir deger giriniz." << endl;
        }
    }
}
