# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-15

# Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu

**Ders:** BLP 205 - Veri Yapıları (2026-2027 Güz Dönemi)  
**Kurum:** Doğuş Üniversitesi MYO - Bilgisayar Programcılığı  
**Programlama Dili:** C++ (C++11 ve üzeri)  
**Proje türü:** Menülerle kullanılan konsol uygulaması

---

## 1. Projenin Amacı
Bu proje; **çift yönlü doğrusal bağlı liste**, **tek yönlü dairesel bağlı liste**, **bağlı liste tabanlı yığın (Stack)**, **bağlı liste tabanlı kuyruk (Queue)**, **sıralama/arama algoritmaları (Bubble Sort, Insertion Sort, Quick Sort, Binary Search)** ve **ağırlıklı yönsüz graf (komşuluk matrisi, BFS, DFS, Dijkstra)** yapılarını tek bir kampüs kütüphanesi otomasyonunda birleştirir.

## 2. Kullanılan Veri Yapıları
| Veri yapısı | Kullanıldığı yer | Dosya |
|---|---|---|
| Çift yönlü doğrusal bağlı liste | Kitap kataloğu (`KitapNode`, `prev`/`next`) | `modul1.cpp` |
| Tek yönlü dairesel bağlı liste | Duyuru panosu (`DuyuruNode`, son düğüm başı gösterir) | `modul1.cpp` |
| Yığın (Stack, LIFO) | İşlem geçmişi (`StackNode`) | `modul2.cpp` |
| Kuyruk (Queue, FIFO) | Ödünç kitap bekleme sırası (`QueueNode`) | `modul2.cpp` |
| Dizi | Sıralama/arama için kitap dizisi (`KitapBilgi[]`) | `modul3.cpp` |
| 2 boyutlu dizi (komşuluk matrisi) | Kampüs grafı (6 birim) | `modul4.cpp` |

## 3. Dosya Yapısı
```text
├── main.cpp                # Ana menü, örnek veri yükleme, hızlı demo, bellek temizliği
├── ortak.h                 # KitapBilgi yapısı, güvenli giriş fonksiyonları
├── modul1.h / modul1.cpp   # Modül 1: bağlı listeler ve dosya işlemleri
├── modul2.h / modul2.cpp   # Modül 2: yığın ve kuyruk
├── modul3.h / modul3.cpp   # Modül 3: sıralama ve arama
├── modul4.h / modul4.cpp   # Modül 4: graf, BFS, DFS, Dijkstra
├── kutuphane_katalog.txt   # Örnek dosya çıktısı (program çalışınca yeniden oluşturulur)
├── ekran_goruntuleri/      # Ana menü ve her modülden örnek ekran görüntüsü
├── GOREV_DAGILIMI.md       # Üye bazlı görev tablosu
└── TEST_SENARYOLARI.md     # Test tablosu
```

## 4. Derleme ve Çalıştırma
```bash
g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
./kutuphane          # Windows: kutuphane.exe
```

## 5. Menü Özeti
| Menü | İçerik |
|---|---|
| **1 - Modül 1** | Başa/sona/araya kitap ekle, ID ile sil, ileri/geri listele, katalog analizi, duyuru panosu, dosyaya yaz/oku |
| **2 - Modül 2** | Kuyruğa ekle (Enqueue), hizmet ver (Dequeue), kuyruğu listele, yığını listele, Peek, Pop, Push (elle not) |
| **3 - Modül 3** | Bubble vs Insertion Sort (sayfa sayısı), Quick Sort (ID) ve Binary Search |
| **4 - Modül 4** | Komşuluk matrisi, BFS, DFS, Dijkstra en kısa rota |
| **5** | Hızlı tam demo (dört modülü sırayla çalıştırır) |
| **0** | Belleği `delete` ile temizle ve çık |

Kampüs modeli referanstaki 6 birimdir: Merkez Kütüphane, MYO Bilgisayar Laboratuvarı, Mühendislik Binası, Öğrenci İşleri, Yemekhane ve Sosyal Alan, Konferans Salonu (kenar ağırlıkları metre cinsinden yürüme mesafesidir).

## 5.1 Örnek Kullanım
```text
Seciminiz: 4          -> Modül 4
Alt Seciminiz: 4      -> Dijkstra
Baslangic bina numarasi (0-5): 0
Hedef bina numarasi (0-5): 3
En Kisa Mesafe : 330 metre
Izlenen Rota   : [0] Merkez Kutuphane -> [2] Muhendislik Binasi -> [3] Ogrenci Isleri
```
Başlangıçta 6 kitap, 3 duyuru ve kuyrukta 3 öğrenci hazır yüklenir; böylece her modül hemen denenebilir.

## 6. Bilinen Sınırlılıklar
- Dosyadan okuma, kayıtları ekranda gösterir; listeye geri yüklemez.
- Metin alanlarında `|` karakteri dosya ayıracı olduğu için kabul edilmez.
- Yığındaki **Pop**, yapılan işlemi geri almaz; yalnızca işlem kaydını yığından çıkarır.
- Quick Sort son elemanı pivot alır; zaten sıralı dizide en kötü durum O(n²) olur.
- Kitap ID'si ve sayfa sayısı pozitif tam sayı olmalıdır; ID benzersizdir.
- Girdi akışı kapanırsa (Ctrl+Z / Ctrl+D) program `0` seçilmiş gibi temiz şekilde kapanır.
- Kod, yorumlar ve konsol mesajları yönerge gereği Türkçe karakter içermez (ASCII).
