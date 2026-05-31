#include "bird.hpp"
#include <cstdio>

// Kurucu fonksiyon kuşun ilk ayarlarını yapar
Kus::Kus() {
    yercekimi = 0.6f;
    hiz = 0.f;
    ziplaGucu = -9.f;

    // SFML nesneleri dinamik olarak heap üzerinde oluşturur
    doku = new sf::Texture();
    
    // SFML 2.x standardı olan loadFromFile fonksiyonu
    if (!doku->loadFromFile("./bird_up.png")) {
        printf("HATA: bird_up.png yuklenemedi!\n");
    }
    
    sprite = new sf::Sprite(*doku);
    sprite->setScale({0.11f, 0.11f});    // Kuş boyutunu ayarlar
    sprite->setPosition({100.f, 250.f}); // Başlangıç pozisyonu
}

// Bellek sızıntısını önlemek için yıkıcı fonksiyon
Kus::~Kus() {
    delete sprite;
    delete doku;
}

void Kus::guncelle() {
    hiz += yercekimi;
    sprite->move({0.f, hiz});

    // Kuşun hızına göre dönme hareketi (Açı verme)
    float aci = hiz * 3.f;
    if (aci > 30.f) aci = 30.f;
    if (aci < -30.f) aci = -30.f;
    
// SFML 2.5 ve sonrası için setRotation fonksiyonu derece cinsinden açı alır
    sprite->setRotation(sf::degrees(aci)); 
}

void Kus::zipla() {
    hiz = ziplaGucu; // Hızı yukarı yönlü zıplatma gücüne eşitler
}

void Kus::ciz(sf::RenderWindow& pencere) {
    pencere.draw(*sprite);
}

sf::FloatRect Kus::getBounds() const {
    return sprite->getGlobalBounds(); // Çarpışma kutusunu döner
}