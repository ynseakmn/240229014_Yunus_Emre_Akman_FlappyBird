# 240229014_Yunus_Emre_Akman_FlappyBird
# YZM104 Programlama II - Flappy Bird Oyunu

## Öğrenci Bilgileri

* **Geliştirici:** Yunus Emre Akman - 240229014
* **Üniversite:** Kocaeli Üniversitesi (KOÜ)
* **Fakülte:** Mühendislik Fakültesi
* **Bölüm:** Yazılım Mühendisliği Bölümü

## Proje Açıklaması

Bu proje, C++ dili ve SFML grafik kütüphanesi kullanılarak geliştirilmiş modüler bir Flappy Bird klonudur. 
Projede nesne yönelimli programlama (OOP) prensipleri en ince ayrıntısına kadar uygulanmış olup, oyun bileşenleri tamamen bağımsız sınıflar (`Class`) halinde tasarlanmıştır. Oyuncu, yerçekimine karşı kuşu havada tutarak sağdan sola akan dinamik boru engellerinin arasından geçmeyi ve en yüksek skoru (BEST Score) elde etmeyi hedefler.

## Oyun Özellikleri

* **Klavye Kontrollü Fizik Sistemi:** `SPACE` tuşu ile tetiklenen zıplama gücü ve sürekli etki eden yerçekimi ivmesi.
* **Açısal Animasyon Algoritması:** Kuşun dikey hız vektörüne bağlı olarak düşerken aşağıya, zıplarken yukarıya doğru dinamik olarak bükülmesi (`setRotation`).
* **Gelişmiş Hitbox Tasarımı:** Oyun dengesi için `0.11f` oranında küçültülmüş hassas kuş boyutu ve boruların üst kısımlarındaki genişletilmiş 3D başlık (bilezik) çerçeveleri.
* **Gerçek Zamanlı Kesişim Testleri:** SFML standardına uygun milimetrik çarpışma algılama mekanizması.
* **Matematiksel Yazı Ortalama:** Oyun bittiğinde ekrana gelen metinlerin çözünürlüğe göre otomatik merkezlenmesi `(Ekran Genişliği - Yazı Genişliği) / 2`.
* **Kalıcı Yüksek Skor (BEST) Sistemi:** Oyun sıfırlansa dahi kırılan en yüksek rekoru hafızada tutan sarı renkli dinamik gösterge.
* **Görsel Ölçekleme Donatısı:** Farklı çözünürlükteki arka plan görsellerini en-boy oranını bozmadan $800 \times 600$ ekrana tam sığdıran matematiksel `setScale` filtresi.
* **Modüler Proje Yapısı:** Ayrıştırılmış başlık (`.hpp`) ve kaynak (`.cpp`) dosyaları yönetimi.
* **CMake Destekli Derleme Sistemi:** Modern ve çapraz platform uyumlu derleme altyapısı.

## Oyun Nasıl Oynanır?

1. Oyuncu, ekrandaki sarı kuşu kontrol eder. Kuş yerçekimi sebebiyle sürekli aşağı düşme eğilimindedir.
2. `SPACE` tuşuna her basıldığında kuş yukarı doğru ivme kazanır.
3. Sağ taraftan rastgele dikey konumlarda üretilen boruların arasından güvenle geçmek gerekir. Her başarılı geçiş oyuncuya **+1 Skor** kazandırır.
4. Kuş borulara çarparsa veya ekran sınırlarının dışına (üst/alt) taşarsa oyun durur ve **"OYUN BITTI"** ekranı gelir.
5. Oyun bittiğinde `SPACE` tuşuna basılarak oyun, borular ve anlık skor sıfırlanır; rekor kırılmaya devam edilir.

## Kontroller

| Tuş | Görev |
| :---: | :--- |
| **SPACE** | Oyundayken kuşu zıplatır. Oyun bittiğinde oyunu sıfırlayıp yeniden başlatır. |
| **Pencere Kapatma (X)** | Oyundan güvenli bir şekilde çıkış yapar. |

## Kullanılan Teknolojiler

| Teknoloji | Sürüm | Açıklama |
| :--- | :--- | :--- |
| **C++** | C++17 | Oyun mekanikleri, matematiksel oranlamalar ve OOP mimarisi |
| **SFML** | 2.6.1 / 3.0 | Grafik çizim motoru, doku (Texture) yönetimi ve olay (Event) yakalama |
| **GCC / G++** | 14.2.0 | Derleyici (Compiler) |
| **Git** | 2.54.0 | Versiyon kontrol sistemi ve dal (Branching) yönetimi |
| **CMake** | 3.10+ | Çapraz platform derleme (Build) sistemi |
| **VS Code** | Güncel | Kod geliştirme ve terminal ortamı |
| **MSYS2 UCRT64** | Güncel | Windows üzerinde GCC ve SFML paket araç yönetimi |

## Proje Yapısı

```text
src/
├── main.cpp                  # Giriş noktası ve ana oyun nesnesinin çalıştırılması
├── oyun.cpp                  # Game Loop, olay işleme, güncelleme ve çizim mantığı
├── bird.cpp                  # Kuş fiziği, hareket, konum ve dönüş açısı kodları
└── pipe.cpp                  # Boruların üretilmesi, sola kayması ve silinmesi

include/
├── oyun.hpp                  # Oyun sınıfı tanımı ve bellek pointer yönetimi
├── bird.hpp                  # Kuş sınıfı tanımı ve sınır belirleme (Bounds)
└── pipe.hpp                  # Boru sınıfı tanımı ve 3D başlık boyutları

assets/
├── font.ttf                  # Skor ve oyun bitti yazılarının font dosyası
├── bird_up.png               # Kuş nesnesinin görsel dokusu
└── background.png            # Ekrana otomatik sığdırılan arka plan görseli

## Derleme ve Çalıştırma

### Gereksinimler
* **C++17 Destekli Derleyici:** GCC / G++ (Sürüm 14.2.0 veya üzeri)
* **SFML Kütüphanesi:** SFML 2.6.1 / 3.0 (Grafik ve pencere yönetimi için sistemde kurulu olmalıdır)
* **CMake:** CMake 3.10 veya üzeri (Modern build konfigürasyonu için)
* **Git:** Versiyon kontrolü ve branch yönetimi için Git 2.54.0 veya üzeri

### Projeyi Klonlama

```powershell
git clone https://github.com/ynseakmn/240229014_Yunus_Emre_Akman_FlappyBird.git
cd 240229014_Yunus_Emre_Akman_FlappyBird

### Derleme
```powershell
mkdir build
cd build
cmake ..
cmake --build .

### Çalıştırma

Derleme işlemi başarıyla tamamlandıktan sonra oluşan çalıştırılabilir dosyayı (executable) işletim sisteminize uygun olarak aşağıdaki komutlarla başlatabilirsiniz:

**Windows:**
```powershell
.\build\FlappyBird.exe

## GitHub Repo

🔗 [240229014_Yunus_Emre_Akman_FlappyBird](https://github.com/ynseakmn/240229014_Yunus_Emre_Akman_FlappyBird)

## Demo Video

🎬 [Proje Demo Videosu](https://drive.google.com/file/d/1npFkKjHJAREBgV8xC-i5oZv2nUjZwLNA/view?usp=sharing)