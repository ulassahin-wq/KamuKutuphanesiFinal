#ifndef MODUL7_8_H
#define MODUL7_8_H

#include "Liste.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <chrono>

using namespace std;

// --- MODÜL 7: VERİ SIKIŞTIRMA İÇİN YARDIMCI YAPILAR ---
// Huffman ağacı için basit bir düğüm yapısı tanımladık
struct HuffmanDugum
{
    char veri;
    int frekans;
    HuffmanDugum *sol;
    HuffmanDugum *sag;

    HuffmanDugum(char v, int f)
    {
        veri = v;
        frekans = f;
        sol = sag = NULL;
    }
};

// düğümleri frekansına göre sıralamak için karşılaştırıcı
struct Karsilastir
{
    bool operator()(HuffmanDugum *sol, HuffmanDugum *sag)
    {
        return sol->frekans > sag->frekans;
    }
};

class VeriSikistirma
{
private:
    Kayit *head;
    string tumVerileriBirlestir(); // Sıkıştırılacak metni elde etmek için
    void huffmanKodUzunluklariniBul(HuffmanDugum *kok, int derinlik, int &toplamBit);

public:
    VeriSikistirma(Kayit *h);

    // Modül 7 İsterleri
    void frekansAnalizi();       // 1. İşlev
    int huffmanSikistirma();     // 2. İşlev (Sıkıştırılmış boyutu döner)
    int lzwSikistirma();         // 3. İşlev (Sıkıştırılmış boyutu döner)
    int shannonFanoSikistirma(); // 4. İşlev (Sıkıştırılmış boyutu döner)
    void oranKarsilastir();      // 5. İşlev
};

// --- MODÜL 8: PERFORMANS & DİZİ ANALİZİ İÇİN YARDIMCI YAPILAR ---
class PerformansAnalizi
{
private:
    Kayit *head;
    vector<int> sonErisilenler; // Son 10 erişimi tutmak için

public:
    PerformansAnalizi(Kayit *h);

    // Modül 8 İsterleri
    void erisimKaydet(int id);          // 1. İşlev (Son 10 kaydı tutar)
    void sonErisilenleriListele();      // 1. İşlevin devamı
    void aramaPerformansiKarsilastir(); // 2. İşlev (Binary vs Linear)
    void modulCalismaSureleri();        // 3. İşlev
    void ortalamaSureHesapla();         // 4. İşlev
    void enHizliYapiOnerisi();          // 5. İşlev
};

#endif