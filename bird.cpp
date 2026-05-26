#include "bird.hpp"

// Kuşun başlangıç değerlerini ve fizik kurallarını tanımlar.
Kus::Kus() : texUp(nullptr), bosGeciciTex(sf::Vector2u(1, 1)), kusSprite(bosGeciciTex) {
    velocity = 0.f;       // Başlangıç düşme hızı
    gravity = 0.5f;       // Yerçekimi ivmesi 
    jumpHeight = -10.f;   // Zıplama gücü 
    
    kusSprite.setPosition(sf::Vector2f(100.f, 300.f)); // Ekranda doğacağı ilk koordinat
}

// Oyundan gelen TEK gerçek resmi kuşa bağlar
void Kus::dokulariBagla(const sf::Texture& up) {
    texUp = &up;
    kusSprite.setTexture(*texUp); 
    
    kusSprite.setTextureRect(sf::IntRect({0, 0}, {1142, 776}));// Resmin tamamını kullanır
    kusSprite.setScale(sf::Vector2f(0.105075f, 0.11751f)); // Resmi kuşa uygun şekilde ölçeklendirir
}

// Kuşun zıplamasını sağlar.
void Kus::zipla() {
    velocity = jumpHeight; // Zıplama gücünü hız olarak uygular
}

// Oyunun her karesinde kuşun konumunu ve hızını günceller.
void Kus::guncelle() {
    velocity += gravity;                                
    kusSprite.move(sf::Vector2f(0.f, velocity)); // Kuşun düşme hızını ve konumunu günceller

   if (velocity < 0) {
    // SFML 3'te açı oluşturmanın kesin yolu: sf::degrees() fonksiyonudur
    kusSprite.setRotation(sf::degrees(-20.f)); 
} else {
    float yeniAci = velocity * 4.f;// Hız arttıkça kuşun aşağı bakma açısı artar
    if (yeniAci > 20.f) yeniAci = 20.f;
    
    // Küçük harfle sf::degrees kullanarak float'ı sf::Angle'a çeviriyoruz
    kusSprite.setRotation(sf::degrees(yeniAci));
}


}

// Kuşu oyun penceresine çizer.
void Kus::ciz(sf::RenderWindow& pencere) {
    pencere.draw(kusSprite); // Kuşun sprite'ını ekrana çizer
}

sf::FloatRect Kus::getBounds() {
    sf::Vector2f pozisyon = kusSprite.getPosition();// Kuşun sprite'ının pozisyonunu alır
    
    // Büyüyen kuşun gövdesine tam oturan, dar ama yüksek yeni kutu.
    // Şapkayı ve ayakları içine alır ama sol ve sağdan %10 kırpar.
    return sf::FloatRect(
        {pozisyon.x + 20.f, pozisyon.y + 2.f}, // Kuşun gövdesinin tam orta noktasını hesaplar
        {70.f, 42.f} // Kuşun gövdesine tam oturan, dar ama yüksek yeni kutu. Şapkayı ve ayakları içine alır ama sol ve sağdan %10 kırpar.
    );
}

// Hafıza kilitlerini engelleyen sıfırlama fonksiyonu
void Kus::yenidenBasla() {
    velocity = 0.f; // Hızı sıfırlar
    kusSprite.setPosition(sf::Vector2f(100.f, 300.f)); // Kuşu başlangıç pozisyonuna geri getirir
}