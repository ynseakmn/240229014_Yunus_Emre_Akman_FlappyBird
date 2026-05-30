#ifndef OYUN_HPP
#define OYUN_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "bird.hpp"
#include "pipe.hpp"

class Oyun {
private:
    sf::RenderWindow pencere;
    sf::Texture* arkaPlanDoku;
    sf::Sprite* arkaPlanSprite;
    Kus* kus; // Kuş nesnesi pointer yapısında tutuluyor
    std::vector<Pipe> borular;
    sf::Clock boruZamanlayici;
    bool oyunBitti;
    int skor;
    int enYuksekSkor;
    sf::Text* enYuksekSkorYazisi;
// Yazılar için font ve text nesneleri
    sf::Font font;
    sf::Text* skorYazisi;
    sf::Text* oyunBittiYazisi;
    sf::Text* yenidenBaslaYazisi;
// Oyun döngüsü için gerekli fonksiyonlar
    void olaylari_isle();
    void guncelle();
    void ciz();
    void sifirla();
// Oyun döngüsü için gerekli fonksiyonlar
public:
    Oyun();
    ~Oyun(); // Bellek temizliği için yıkıcı fonksiyon
    void calistir();
};

#endif