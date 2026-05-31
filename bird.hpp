#ifndef BIRD_HPP
#define BIRD_HPP

#include <SFML/Graphics.hpp>

class Kus {
private:
    sf::Texture* doku;    // Kuşun görselini hafızada tutar (Pointer)
    sf::Sprite* sprite;   // Görseli ekranda konumlandırır ve çizer (Pointer)
    float yercekimi;      // Kuşun aşağı düşme ivmesi
    float hiz;            // Kuşun anlık dikey hızı
    float ziplaGucu;      // Boşluk tuşuna basıldığında yukarı fırlama gücü

public:
    Kus();
    ~Kus(); // Bellek temizliği için yıkıcı fonksiyon
    void guncelle();
    void zipla();
    void ciz(sf::RenderWindow& pencere);
    sf::FloatRect getBounds() const; // Çarpışma kutusunu (hitbox) döner
};

#endif