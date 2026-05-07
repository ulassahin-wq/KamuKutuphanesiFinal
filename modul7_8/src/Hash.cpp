#include "../include/Hash.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Kitap ID'sini kullanarak tablo için uygun bir indeks üreten hash fonksiyonu
int Hash::hashFonksiyonu(int id) {
    // Tablo boyutumuz 100 olduğu için mod alma yöntemiyle 0-99 arası bir yer belirliyoruz
    return id % 100;
}

// Ana listedeki kitap verilerini hash tablosuna yerleştiren fonksiyon
void Hash::tabloyuDoldur(Liste* liste) {
    Kayit* t = liste->getHead(); // Listenin başından verileri çekmeye başlıyoruz
    collisionSayisi = 0;         // Her dolumda çakışma sayacını sıfırlıyoruz

    while (t != nullptr) {
        int index = hashFonksiyonu(t->id);

        // Linear Probing (Doğrusal Arama): Eğer hesaplanan indeks doluysa, bir sonraki boş hücreyi arıyoruz
        while (tablo[index].dolu) {
            collisionSayisi++; // Aynı indekse denk gelen her veri için çakışmayı kaydediyoruz
            index = (index + 1) % 100; // Dairesel olarak tabloyu gezmeye devam et
        }

        // Boş bulunan uygun hücreye ID ve puan bilgilerini kaydediyoruz
        tablo[index].id = t->id;
        tablo[index].puan = t->puan;
        tablo[index].dolu = true;

        t = t->next; // Listeden bir sonraki kitaba geç
    }
}

// ID üzerinden karmaşık listeleri gezmeden, direkt hesaplamayla puan bilgisini getiren fonksiyon
double Hash::idyeGorePuanBul(int id) {
    int index = hashFonksiyonu(id);
    int baslangic = index;

    // Aranan ID bulunana veya tamamen boş bir hücreye denk gelene kadar arama yapıyoruz
    while (tablo[index].dolu) {
        if (tablo[index].id == id) {
            return tablo[index].puan; // ID eşleşirse puanı döndür
        }
        index = (index + 1) % 100;
        if (index == baslangic) break; // Tüm tabloyu gezdiysek aramayı bitir
    }
    return -1.0; // Eğer ID hiçbir yerde bulunamadıysa hatalı değer döndür
}

// Tablonun yüzde kaçının dolu olduğunu hesaplayan analiz fonksiyonu
double Hash::getLoadFactor() {
    int doluHucre = 0;
    for (int i = 0; i < 100; i++) {
        if (tablo[i].dolu) doluHucre++; // Dolu olan hücreleri sayıyoruz
    }
    // Dolu hücre sayısını toplam hücre sayısına (100) bölerek oranı buluyoruz
    return (double)doluHucre / 100.0;
}

// Sistemin genel performansını (çakışma ve doluluk oranı) ekrana basan raporlama fonksiyonu
void Hash::dolulukAnalizi() {
    cout << "\n--- HASH ANALIZ MOTORU PERFORMANS RAPORU ---\n";
    cout << "Toplam Carpisma (Collision) Sayisi: " << collisionSayisi << endl;
    // Ondalıklı gösterim ile doluluk yüzdesini kullanıcıya sunuyoruz
    cout << "Doluluk Orani (Load Factor): %" << fixed << setprecision(2) << getLoadFactor() * 100 << endl;
    cout << "--------------------------------------------\n";
}