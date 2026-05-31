#include "oyun.hpp"
#include <ctime> 
#include <cstdio>  
#include <string>   // Sayıları yazıya (string) çevirir

// Kurucuda oyunBitti değişkenini false ve skoru 0 ile başlatır
// VideoMode artık süslü parantez içine alınır!
Oyun::Oyun() : pencere(sf::VideoMode({800, 600}), "Flappy Bird KOU"), oyunBitti(false), skor(0), enYuksekSkor(0) {
    pencere.setFramerateLimit(60); // FPS'i 60 ile sınırlayarak oyunun her bilgisayarda aynı hızda çalışmasını sağlar
    srand(time(NULL)); // Rastgelelik sağlar

    // SFML 3.0'ın modern font yükleme mekanizması
    if (!font.openFromFile("font.ttf")) {
        printf("HATA: font.ttf dosyasi bulunamadi!\n");
    }
    
    // Kuş ve Yazı nesneleri güvenli bir şekilde heap üzerinde oluşturuluyor
    kus = new Kus();

    arkaPlanDoku = new sf::Texture();
if (!arkaPlanDoku->loadFromFile("./background.png")) {
    printf("HATA: background.png yuklenemedi!\n");
}
arkaPlanSprite = new sf::Sprite(*arkaPlanDoku);
// Görselinin boyutuna göre buradaki oranları değiştirebilirsin kanki
arkaPlanSprite->setScale({1.0f, 1.0f});
arkaPlanSprite->setScale({ 800.f / arkaPlanDoku->getSize().x, 600.f / arkaPlanDoku->getSize().y });

    skorYazisi = new sf::Text(font);
    oyunBittiYazisi = new sf::Text(font);
    yenidenBaslaYazisi = new sf::Text(font);
    enYuksekSkorYazisi = new sf::Text(font);

    // Skor yazısının ekrandaki görsel ayarları
    skorYazisi->setString("0");                  // Başlangıçta 0 yazar
    skorYazisi->setCharacterSize(50);            // Yazı boyutu
    skorYazisi->setFillColor(sf::Color::White);  // Yazı rengi beyaz 
    skorYazisi->setPosition({10.f, 10.f});       // Sol üst köşede durur

    enYuksekSkorYazisi->setString("BEST: 0");
    enYuksekSkorYazisi->setCharacterSize(30);
    enYuksekSkorYazisi->setFillColor(sf::Color::Yellow); // Altın sarısı rekor rengi
    enYuksekSkorYazisi->setPosition({630.f, 15.f}); // Sağ üst köşede durur

    // Oyun Bitti Yazısı Ayarları
    oyunBittiYazisi->setString("OYUN BITTI");
    oyunBittiYazisi->setCharacterSize(60);
    oyunBittiYazisi->setFillColor(sf::Color::Red); // Dikkat çekmesi için kırmızı renk
    float bittiX = (800.f - oyunBittiYazisi->getGlobalBounds().size.x) / 2.f;// Oyun bitti yazısını tam ortaya hizalar
    oyunBittiYazisi->setPosition({bittiX, 200.f});

    // Yeniden Başlat Yazısı Ayarları
    yenidenBaslaYazisi->setString("Yeniden Baslamak Icin SPACE'e Bas");
    yenidenBaslaYazisi->setCharacterSize(25);
    yenidenBaslaYazisi->setFillColor(sf::Color::Yellow); // Altın sarısı renk kontrastı
    float yenidenX = (800.f - yenidenBaslaYazisi->getGlobalBounds().size.x) / 2.f;// Yeniden başlat yazısını da tam ortaya hizalar
    yenidenBaslaYazisi->setPosition({yenidenX, 300.f});
}

// Bellek sızıntısını önlemek için yıkıcı fonksiyon
Oyun::~Oyun() {
    delete kus;
    delete skorYazisi;
    delete oyunBittiYazisi;
    delete yenidenBaslaYazisi;
    delete enYuksekSkorYazisi;
    delete arkaPlanSprite;
    delete arkaPlanDoku;
}

// Oyunu sıfırlar
void Oyun::sifirla() {
    delete kus;                // Eski kuşu hafızadan sil
    kus = new Kus();           // Yeni kuşu tertemiz baştan oluştur
    borular.clear();           // Ekrandaki tüm boruları siler
    boruZamanlayici.restart(); // Zamanlayıcıyı baştan başlatır
    oyunBitti = false;         // Oyunu devam ettir
    skor = 0;                  // Oyun sıfırlandığında skor da sıfırlanır
    skorYazisi->setString("0"); // Oyun sıfırlanınca ekrandaki yazı da sıfırlanır
}

void Oyun::calistir() {
    while (pencere.isOpen()) {
        olaylari_isle();
        guncelle();
        ciz();
    }
}

void Oyun::olaylari_isle() {
    // SFML 3.0'ın modern olay işleme mekanizması (std::optional ile)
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
                    kus->zipla(); 
                }
            }
        }
    }
}

void Oyun::guncelle() { 
    // Eğer oyun bittiyse hiçbir şeyin yerini değiştirmez
    if (oyunBitti) return; 

    kus->guncelle(); 

    sf::FloatRect kusKutusu = kus->getBounds();

    // Kuşun ekranın üstünden veya altından çıkıp yanma kontrolü (SFML 3.0 position/size yapısı)
    if (kusKutusu.position.y + kusKutusu.size.y > 600.f || kusKutusu.position.y < 0.f) {
        oyunBitti = true;
    }

    if (boruZamanlayici.getElapsedTime().asSeconds() > 1.5f) {
        // Üst borunun yüksekliği rastgele 100 ile 300 piksel arası
        float rastgeleY = (rand() % 200) + 100.f;
        
        // Ekranın en sağına (X=800), rastgele deliğe sahip bir boru ekler
        borular.push_back(Pipe(800.f, rastgeleY, 150.f)); 
        
        boruZamanlayici.restart(); // Saati sıfırlar
    }

    // Listedeki tüm boruları sola kaydırır
    for (size_t i = 0; i < borular.size(); i++) {
        borular[i].guncelle();

        // Çarpışma kontrolü (SFML 3.0'da findIntersection ile)
        if (kusKutusu.findIntersection(borular[i].getUstBounds()) || 
            kusKutusu.findIntersection(borular[i].getAltBounds())) {
            oyunBitti = true; // Çarptık!
        }

        // Skor artırma kontrolü (SFML 3.0 position/size yapısı)
        if (!borular[i].isGecildi() && kusKutusu.position.x > borular[i].getUstBounds().position.x + borular[i].getUstBounds().size.x) {
            skor++; // Skoru 1 artırır
            borular[i].setGecildi(); // Bu borunun skorunu sadece 1 kere artırmak için işaretler
            skorYazisi->setString(std::to_string(skor)); // Skoru ekrandaki yazıya ata

            if (skor > enYuksekSkor) {
                enYuksekSkor = skor;
                enYuksekSkorYazisi->setString("BEST: " + std::to_string(enYuksekSkor));
            }

            printf("Guncel Skor: %d\n", skor); // Terminale güvenle yazar
        }

        // Eğer boru ekranın solundan tamamen çıktıysa onu listeden siler
        if (borular[i].ekrandanCiktiMi()) {
            borular.erase(borular.begin() + i);
            i--; // Listeden eleman sildiğimiz için sayacı bir geri alır
        }
    }
}

void Oyun::ciz() {
    pencere.clear(sf::Color::Cyan); // Arka plan rengini gökyüzü mavisi yapar
    pencere.draw(*arkaPlanSprite); // Her şeyden önce arka plan çizilir
    
    // Listedeki bütün boruları ekrana çizer
    for (size_t i = 0; i < borular.size(); i++) {
        borular[i].ciz(pencere);
    }

    kus->ciz(pencere);            // Kuşu ekrana çizer
    pencere.draw(*skorYazisi);    // Skor yazısını sol üst köşeye çizer
    pencere.draw(*enYuksekSkorYazisi); // En yüksek skor yazısını sağ üst köşeye çizer

    // Eğer oyun bittiyse ekrana bitiş metinlerini basar
    if (oyunBitti) {
        pencere.draw(*oyunBittiYazisi);
        pencere.draw(*yenidenBaslaYazisi);
    }

    pencere.display();
}