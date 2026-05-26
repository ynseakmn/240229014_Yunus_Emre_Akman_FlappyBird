#ifndef KUS_HPP
#define KUS_HPP

#include <SFML/Graphics.hpp>

class Kus {
    
private:
    sf::Texture bosGeciciTex;   // SFML 3'ün boş sprite'ı delmek için kullanacağımız doku
    sf::Sprite kusSprite;       // Eski kusSekli yerine artık resmi olan düz sprite nesnesi
    const sf::Texture* texUp;   // Yükleyeceğimiz kuş resminin RAM'deki adresini tutar

    float velocity;
    float gravity;
    float jumpHeight;

public:
    Kus(); 
    // Kuş ilk açıldığında oyun.cpp'den gelecek olan resmi bu fonksiyonla kuşa bağlar
    void dokulariBagla(const sf::Texture& up); 
    
    void zipla();
    void guncelle();
    void ciz(sf::RenderWindow& pencere);
    sf::FloatRect getBounds();
    void yenidenBasla();
};

#endif