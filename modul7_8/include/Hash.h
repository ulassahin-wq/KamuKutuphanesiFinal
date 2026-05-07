#ifndef HASH_H
#define HASH_H

#include "Liste.h"

// Hash tablosunda verilerin saklanacaðý hücre yapýsý
struct HashDugum {
    int id;         // Kayýt ID'si 
    double puan;    // ID'ye karþýlýk gelen performans puaný
    bool dolu;      // Hücrenin boþ mu dolu mu olduðunu takip etmek için
};

class Hash {
private:
    HashDugum tablo[100];   // 100 elemanlýk sabit boyutlu hash tablosu
    int collisionSayisi;    // Çakýþma analizi için tutulan sayaç

public:
    // Baþlangýç deðerlerini atayan ve tabloyu temizleyen yapýcý fonksiyon
    Hash() : collisionSayisi(0) {
        for (int i = 0; i < 100; i++) tablo[i].dolu = false;
    }

    // Ana listedeki tüm verileri hýzlý eriþim için hash tablosuna aktarýr
    void tabloyuDoldur(Liste* liste);

    // ID deðerinden tablo indeksi üreten matematiksel hash fonksiyonu
    int hashFonksiyonu(int id);

    // Tablonun doluluk oranýný (Load Factor) hesaplayan yardýmcý fonksiyon
    double getLoadFactor();

    // ID üzerinden karmaþýk arama yapmadan direkt puana eriþim saðlar (Hýzlý Sorgu)
    double idyeGorePuanBul(int id);

    // Sistemin performans raporu: Çakýþma miktarý ve doluluk analizi sonuçlarýný verir
    void dolulukAnalizi();
};

#endif