#include "oyun.hpp"
#include <ctime> 
#include <iostream> // Skoru terminale yazdırır
#include <string>   // Sayıları yazıya (string) çevirir

// Kurucuda oyunBitti değişkenini false ve skoru 0 ile başlatır
Oyun::Oyun() : pencere(sf::VideoMode({800, 600}), "Flappy Bird KOU"), oyunBitti(false), skor(0) {
    std::cout << "[DEBUG] Oyun baslatiliyor... Pencere acildi." << std::endl;
    pencere.setFramerateLimit(60);// FPS'i 60 ile sınırlayarak oyunun her bilgisayarda aynı hızda çalışmasını sağlar
    srand(time(NULL)); // Rastgelelik sağlar

    // Resimleri diskten yüklüyoruz ve kuşa sadece tek bir resim emanet ediyoruz
    if (!birdUpTex.loadFromFile("bird_up.png")) {
        std::cout << "HATA: bird_up.png yuklenemedi! Klasoru kontrol et." << std::endl;// Eğer resim yüklenemezse hata mesajı verir
    }

    if (!birdUpTex.loadFromFile("bird_up.png")) {
        std::cout << "HATA: bird_up.png yuklenemedi! Klasoru kontrol et." << std::endl;
    } // Eğer resim yüklenemezse hata mesajı verir



    birdUpTex.setSmooth(true);
    birdUpTex.setRepeated(false);

    kus.dokulariBagla(birdUpTex); // Kuşa resmi bağlar

    std::cout << "[DEBUG] Font yukleniyor..." << std::endl;// Font yükleme işlemi sırasında hata kontrolü yapar ve yazıları hazırlar
    
    if (!font.openFromFile("font.ttf")) {
        std::cout << "HATA: font.ttf dosyasi bulunamadi! Klasoru kontrol et." << std::endl;// Eğer font yüklenemezse hata mesajı verir
    } else {
        std::cout << "[DEBUG] Font basariyla yuklendi! Yazilar hazirlaniyor..." << std::endl;// Font başarıyla yüklendiğinde yazıları hazırlar
        
        // FONT VE YAZI AYARLARI 
        skorYazisi.emplace(font);
        oyunBittiYazisi.emplace(font);
        yenidenBaslaYazisi.emplace(font); // Alt metni hafızada oluşturur

        // SKOR YAZISI AYARLARIN (Kırmızı ve 50 punto)
        skorYazisi->setString("0");                  
        skorYazisi->setCharacterSize(50);            
        skorYazisi->setFillColor(sf::Color::Red);  
        skorYazisi->setPosition({10.f, 10.f});       

        // OYUN BİTTİ YAZISI AYARLARIN (Büyük ve Kırmızı)
        oyunBittiYazisi->setString("OYUN BITTI!");
        oyunBittiYazisi->setCharacterSize(100);
        oyunBittiYazisi->setFillColor(sf::Color::Red);
        oyunBittiYazisi->setPosition({200.f, 150.f}); 

        // YENİDEN BAŞLA YAZISI AYARLARI
        yenidenBaslaYazisi->setString("Yeniden baslamak icin Space'e basin");
        yenidenBaslaYazisi->setCharacterSize(30);
        yenidenBaslaYazisi->setFillColor(sf::Color::White); // Ekranda okunaklı olması için beyaz
        yenidenBaslaYazisi->setPosition({210.f, 280.f}); // 100 puntoluk büyük yazının tam altına hizalar
        
        std::cout << "[DEBUG] Yazilar hazir! Oyun dongusune geciliyor." << std::endl;
    }
}

// Oyunu sıfırlar
void Oyun::sifirla() {
    // Kuşu başlangıç pozisyonuna ve durumuna geri getirir
    kus.yenidenBasla(); 

    borular.clear();           // Ekrandaki tüm boruları siler
    boruZamanlayici.restart(); // Zamanlayıcıyı baştan başlatır
    oyunBitti = false;         // Oyunu devam ettir
    skor = 0;                  // Oyun sıfırlandığında skor da sıfırlanır
    if (skorYazisi) skorYazisi->setString("0"); // Oyun sıfırlanınca ekrandaki yazı da sıfırlanır
}

void Oyun::calistir() {// Oyun döngüsü: pencere açık olduğu sürece çalışır
    while (pencere.isOpen()) {
        olaylari_isle();
        guncelle();
        ciz();
    }
}

void Oyun::olaylari_isle() {// Olayları işler: pencere kapatma, klavye girişi vb.
    while (const std::optional olay = pencere.pollEvent()) {
        if (olay->is<sf::Event::Closed>()) {
            pencere.close();
        }
        if (olay->is<sf::Event::KeyPressed>()) {
            if (olay->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space) {
                // Eğer oyun bittiyse ve boşluğa basılırsa oyunu SIFIRLAR, bitmediyse ZIPLAR
                if (oyunBitti) {
                    sifirla(); 
                } else {
                    kus.zipla(); 
                }
            }
        }
    }
}

void Oyun::guncelle() { // Oyun durumunu günceller: kuşun hareketi, boruların hareketi, çarpışmalar, skor vb.
    // Eğer oyun bittiyse hiçbir şeyin yerini değiştirmez, kuşu aşağı düşürme yerinde dondur!
    if (oyunBitti) return; 

    kus.guncelle(); // Kuşun konumunu ve hızını günceller

    sf::FloatRect kusKutusu = kus.getBounds();

    // Kuş ekrandan düşerse veya tavanı aşarsa oyunu bitir
    if (kusKutusu.position.y + kusKutusu.size.y > 600.f || kusKutusu.position.y < 0.f) {
        oyunBitti = true;
    }

    // Belirli aralıklarla (1.5 saniye) yeni borular oluşturur
    if (boruZamanlayici.getElapsedTime().asSeconds() > 1.5f) {
        float rastgeleY = (rand() % 200) + 100.f;
        borular.push_back(Pipe(800.f, rastgeleY, 150.f)); 
        boruZamanlayici.restart(); 
    }

    // Listedeki tüm boruları sola kaydırır ve çarpışmaları denetler
    for (size_t i = 0; i < borular.size(); i++) {
        borular[i].guncelle();

        // Kuşun gövdesinin tam orta noktasını hesaplar
        float kusOrtaYeri = kusKutusu.position.x + (kusKutusu.size.x / 2.0f);
        // Borunun sol başlangıç çizgisini alır
        float boruSolKenari = borular[i].getUstBounds().position.x;

        // EĞER kuşun yarısı henüz borunun sol kenarını GEÇMEDİYSE, çarpışmayı HİÇ KONTROL ETME!
        if (kusOrtaYeri >= boruSolKenari) {
            if (kusKutusu.findIntersection(borular[i].getUstBounds()) || 
                kusKutusu.findIntersection(borular[i].getAltBounds())) {
                oyunBitti = true; // Çarptık!
            }
        }

        // Kuş boruyu tamamen geçtiğinde skoru arttırır
        if (!borular[i].isGecildi() && kusKutusu.position.x > borular[i].getUstBounds().position.x + borular[i].getUstBounds().size.x) {
            skor++; 
            borular[i].setGecildi(); 
            if (skorYazisi) skorYazisi->setString(std::to_string(skor)); // Skoru ekrandaki yazıya yansıtır
        }

        // Ekrandan çıkan boruları listeden silerek hafızayı temizler
        if (borular[i].ekrandanCiktiMi()) {
            borular.erase(borular.begin() + i);
            i--; 
        }
    } 
}

void Oyun::ciz() {
    pencere.clear(sf::Color::Cyan); 
    
    // Listedeki bütün boruları ekrana çizer
    for (size_t i = 0; i < borular.size(); i++) {
        borular[i].ciz(pencere);
    }

    // Kuşu ekrana çizer
    kus.ciz(pencere); 

    // EĞER FONT YÜKLENDİYSE SKORU ÇİZER
    if (skorYazisi) pencere.draw(*skorYazisi); 

    // Eğer kuş bir yere çarptıysa yazıları ekrana çizer
    if (oyunBitti) {
        if (oyunBittiYazisi) pencere.draw(*oyunBittiYazisi);
        if (yenidenBaslaYazisi) pencere.draw(*yenidenBaslaYazisi); 
    }

    pencere.display();
}