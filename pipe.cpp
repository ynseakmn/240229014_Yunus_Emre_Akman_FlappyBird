#include "pipe.hpp"
#include <iostream>

// Boruların konumunu, boyutunu ve rengini ayarlar
Pipe::Pipe(float xPozisyonu, float boslukY, float boslukBoyutu) {
    hiz = 3.0f;          // Borunun sola doğru kayma hızı
    gecildiMi = false;   // Skoru sadece 1 kere artırmak için kullanılır

    float boruGenisligi = 50.f;
    float baslikYuksekligi = 30.f;
    float tasmaPayi = 10.f; // Sola ve sağa 10'ar piksel taşacak (Toplam genişlik 70.f olacak)

    // ==========================================
    // 1. ÜST BORU VE BAŞLIK AYARLARI
    // ==========================================
    ustBoru.setSize(sf::Vector2f(boruGenisligi, boslukY)); 
    ustBoru.setFillColor(sf::Color::Green);
    ustBoru.setPosition(sf::Vector2f(xPozisyonu, 0.f)); 

    // Üst borunun başlığı (Tam en alt ucuna takıyoruz)
    ustBaslik.setSize(sf::Vector2f(boruGenisligi + (tasmaPayi * 2), baslikYuksekligi));
    ustBaslik.setFillColor(sf::Color(0, 200, 0)); // Gövdeden biraz farklı bir yeşil (3D hissi için)
    ustBaslik.setPosition(sf::Vector2f(xPozisyonu - tasmaPayi, boslukY - baslikYuksekligi));

    // ==========================================
    // 2. ALT BORU VE BAŞLIK AYARLARI
    // ==========================================
    float altBoruY = boslukY + boslukBoyutu; 
    altBoru.setSize(sf::Vector2f(boruGenisligi, 600.f - altBoruY)); 
    altBoru.setFillColor(sf::Color::Green);
    altBoru.setPosition(sf::Vector2f(xPozisyonu, altBoruY));

    // Alt borunun başlığı (Tam en üst ucuna takıyoruz)
    altBaslik.setSize(sf::Vector2f(boruGenisligi + (tasmaPayi * 2), baslikYuksekligi));
    altBaslik.setFillColor(sf::Color(0, 200, 0));
    altBaslik.setPosition(sf::Vector2f(xPozisyonu - tasmaPayi, altBoruY));
}

void Pipe::guncelle() { // Boruları ve başlıkları sola kaydırır
    ustBoru.move(sf::Vector2f(-hiz, 0.f));
    altBoru.move(sf::Vector2f(-hiz, 0.f));
    
    // 🎯 BAŞLIKLARI DA AYNI HIZDA SOLA KAYDIRIYORUZ:
    ustBaslik.move(sf::Vector2f(-hiz, 0.f));
    altBaslik.move(sf::Vector2f(-hiz, 0.f));
}

void Pipe::ciz(sf::RenderWindow& pencere) { // Hepsini ekrana çizer
    // Önce gövdeleri çiziyoruz
    pencere.draw(ustBoru);
    pencere.draw(altBoru);
    
    // 🎯 SONRA BAŞLIKLARI ÇİZİYORUZ (Önde görünsünler diye)
    pencere.draw(ustBaslik);
    pencere.draw(altBaslik);
}

bool Pipe::ekrandanCiktiMi() { // Boruların tamamen ekrandan çıkıp çıkmadığını kontrol eder
    return ustBoru.getPosition().x + ustBoru.getSize().x < 0;
}

sf::FloatRect Pipe::getUstBounds() { return ustBoru.getGlobalBounds(); }
sf::FloatRect Pipe::getAltBounds() { return altBoru.getGlobalBounds(); }

bool Pipe::isGecildi() { return gecildiMi; }
void Pipe::setGecildi() { gecildiMi = true; }