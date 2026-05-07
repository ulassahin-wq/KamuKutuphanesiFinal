#ifndef LISTE_H
#define LISTE_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include "LogList.h"

using namespace std;

struct Kayit {
    int id;
    string kitapAdi;
    string yazar;
    string kategori;
    int sayfaSayisi;
    string eklenmeTarihi;
    string erisim;
    string teslimSuresi;
    string durum;
    double puan;
    string kritikNot;
    Kayit* next;
};

class Liste {
private:
    Kayit* head;
    int nextId;
    LogList* log;

public:
    Liste(LogList* l);
    ~Liste();
    
    void ekle(string kitapAdi, string yazar, string kategori, int sayfaSayisi, 
              string erisim, string teslimSuresi, string durum, double puan);
    void kullaniciKayitEkle();
    void sil(int id);
    void guncelle(int id);
    void basligaGoreGuncelle(string arananKitap);
    void listeleZamanaGore();
    void listele();
    int toplamKayit();
    void siralaSayfayaGore();
    void enEskiOnKayit();
    void kritikNotEkle(int id, string n);
    void kritikListele();
    void idIleAra(int id);

    //MODÜL 3: ARAMA VE FİLTRELEME
        void detayliArama(string anahtarKelime);
    void kategoriFiltrele(string kategori);

    // MODÜL 4: İSTATİSTİK VE KARAR DESTEK
    void istatistikRaporu();

    
    // Yardımcı fonksiyonlar (public yapıyoruz)
    string kayitDetayStr(Kayit* k);
    void testKayitlariEkle();

   //Modul 1 icerisindeki private 'head' pointer'ina diger modullerden (Tree, Hash vb.)  erisim saglamak icin kullanilan getter fonksiyonu.
    Kayit* getHead() { return head; }
};

// Global yardımcı fonksiyon (header'da extern ile bildir)
extern string getCurrentDateTime();

#endif