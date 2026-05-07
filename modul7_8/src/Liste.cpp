#define _CRT_SECURE_NO_WARNINGS
#include "../include/Liste.h"
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// getCurrentDateTime TEK BİR YERDE tanımlanıyor
string getCurrentDateTime() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
    return string(buf);
}

// Liste sınıfının kayitDetayStr fonksiyonu
string Liste::kayitDetayStr(Kayit* k) {
    if (!k) return "Bos Kayit";
    stringstream ss;
    ss << "Kitap:" << k->kitapAdi 
       << " | Yazar:" << k->yazar 
       << " | Kategori:" << k->kategori
       << " | Sayfa:" << k->sayfaSayisi
       << " | Erisim:" << k->erisim
       << " | Teslim:" << k->teslimSuresi
       << " | Durum:" << k->durum
       << " | Puan:" << k->puan;
    
    if (!k->kritikNot.empty()) {
        ss << " | KritikNot:" << k->kritikNot;
    }
    return ss.str();
}

Liste::Liste(LogList* l) : head(nullptr), nextId(1001), log(l) {
    testKayitlariEkle();
}

void Liste::testKayitlariEkle() {
    ekle("Sefiller", "Victor Hugo", "Roman", 1487, "Salonda", "0", "Rafta", 9.8);
    ekle("Suç ve Ceza", "Dostoyevski", "Roman", 672, "KisaSureli", "7", "Rafta", 9.5);
    ekle("1984", "George Orwell", "Bilim Kurgu", 352, "Salonda", "0", "Rafta", 9.2);
    ekle("Don Kişot", "Cervantes", "Roman", 1024, "UzunSureli", "30", "Rafta", 9.0);
    ekle("Beyaz Zambaklar Ulkesinde", "Grigory Petrov", "Egitim", 216, "KisaSureli", "15", "Rafta", 8.8);
    ekle("Kürk Mantolu Madonna", "Sabahattin Ali", "Roman", 160, "Salonda", "0", "Rafta", 9.7);
    ekle("Utopia", "Thomas More", "Felsefe", 184, "Salonda", "0", "Rafta", 8.5);
    ekle("Hayvan Ciftligi", "George Orwell", "Hikaye", 152, "KisaSureli", "7", "Rafta", 9.1);
    ekle("Insan Neyle Yasar", "Tolstoy", "Hikaye", 96, "KisaSureli", "7", "Rafta", 8.9);
    ekle("Simyaci", "Paulo Coelho", "Roman", 208, "UzunSureli", "30", "Rafta", 9.3);
    
    cout << "\n[TEST] 10 adet test kaydi otomatik eklendi.\n";
}

void Liste::ekle(string kitapAdi, string yazar, string kategori, int sayfaSayisi, 
              string erisim, string teslimSuresi, string durum, double puan) {
    Kayit* n = new Kayit{
        nextId++, kitapAdi, yazar, kategori, sayfaSayisi, getCurrentDateTime(),
        erisim, teslimSuresi, durum, puan, "", nullptr
    };
    
    if (!head) head = n;
    else {
        Kayit* t = head;
        while(t->next) t = t->next;
        t->next = n;
    }
    
    string detay = kayitDetayStr(n);
    log->logEkle("EKLE", n->id, "-", detay);
    cout << "\n[OK] Kitap basariyla eklendi.\n";
    cout << "     ID: " << n->id << " | " << kitapAdi << " - " << yazar << endl;
}

void Liste::kullaniciKayitEkle() {
    string kitapAdi, yazar, kategori, erisim, teslimSuresi, durum;
    int sayfaSayisi;
    double puan;
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n----- YENI KITAP EKLE -----\n";
    cout << "Kitap Adi: "; getline(cin, kitapAdi);
    cout << "Yazar: "; getline(cin, yazar);
    cout << "Kategori: "; getline(cin, kategori);
    cout << "Sayfa Sayisi: "; cin >> sayfaSayisi;
    cout << "Erisim (Salonda/KisaSureli/UzunSureli): "; cin >> erisim;
    cout << "Teslim Suresi (0-30): "; cin >> teslimSuresi;
    cout << "Durum (Rafta/OduncVerildi/Onarimda): "; cin >> durum;
    cout << "Puan (0-10): "; cin >> puan;
    
    ekle(kitapAdi, yazar, kategori, sayfaSayisi, erisim, teslimSuresi, durum, puan);
}

void Liste::sil(int id) {
    Kayit *t = head, *p = nullptr;
    while(t) {
        if(t->id == id) {
            if(p) p->next = t->next;
            else head = t->next;
            
            string silinenBilgi = kayitDetayStr(t);
            log->logEkle("SIL", id, silinenBilgi, "SISTEMDEN SILINDI");
            delete t;
            cout << "\n[OK] " << id << " nolu kitap silindi.\n";
            return;
        }
        p = t; t = t->next;
    }
    cout << "\n[HATA] Silinecek kitap bulunamadi!\n";
}

void Liste::guncelle(int id) {
    Kayit* k = head;
    while(k && k->id != id) k = k->next;
    
    if(!k) { 
        cout << "\n[HATA] Kayit bulunamadi!\n"; 
        return; 
    }

    string eskiBilgi = kayitDetayStr(k);
    
    cout << "\n----- KITAP GUNCELLEME (ID:" << id << ") -----\n";
    cout << "Eski Kitap Adi (" << k->kitapAdi << "): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, k->kitapAdi);
    
    cout << "Eski Yazar (" << k->yazar << "): ";
    getline(cin, k->yazar);
    
    cout << "Eski Kategori (" << k->kategori << "): ";
    getline(cin, k->kategori);
    
    cout << "Eski Sayfa Sayisi (" << k->sayfaSayisi << "): ";
    cin >> k->sayfaSayisi;
    
    cout << "Eski Erisim (" << k->erisim << "): ";
    cin >> k->erisim;
    
    cout << "Eski Teslim Suresi (" << k->teslimSuresi << "): ";
    cin >> k->teslimSuresi;
    
    cout << "Eski Durum (" << k->durum << "): ";
    cin >> k->durum;
    
    cout << "Eski Puan (" << k->puan << "): ";
    cin >> k->puan;

    string yeniBilgi = kayitDetayStr(k);
    log->logEkle("GUNCELLE", id, eskiBilgi, yeniBilgi);
    cout << "\n[OK] Guncelleme tamamlandi.\n";
}

void Liste::basligaGoreGuncelle(string arananKitap) {
    Kayit* t = head;
    bool bulundu = false;

    while (t) {
        if (t->kitapAdi == arananKitap) {
            bulundu = true;
            break;
        }
        t = t->next;
    }

    if (!bulundu) {
        cout << "\n[HATA] '" << arananKitap << "' kitabi bulunamadi.\n";
        return;
    }

    string eskiBilgi = kayitDetayStr(t);
    
    cout << "\n----- KITAP GUNCELLEME (ID:" << t->id << ") -----\n";
    cout << "Kitap bulundu: " << t->kitapAdi << " - " << t->yazar << endl;
    
    cout << "Yeni Kitap Adi (Mevcut: " << t->kitapAdi << "): ";
    getline(cin, t->kitapAdi);
    
    cout << "Yeni Yazar (Mevcut: " << t->yazar << "): ";
    getline(cin, t->yazar);
    
    cout << "Yeni Kategori (Mevcut: " << t->kategori << "): ";
    getline(cin, t->kategori);
    
    cout << "Yeni Sayfa Sayisi (Mevcut: " << t->sayfaSayisi << "): ";
    cin >> t->sayfaSayisi;
    
    cout << "Yeni Erisim (Mevcut: " << t->erisim << ")\n";
    cout << "  Secenekler: Salonda / KisaSureli / UzunSureli: ";
    cin >> t->erisim;
    
    cout << "Yeni Teslim Suresi (Mevcut: " << t->teslimSuresi << ")\n";
    cout << "  Secenekler: 0-30: ";
    cin >> t->teslimSuresi;
    
    cout << "Yeni Durum (Mevcut: " << t->durum << ")\n";
    cout << "  Secenekler: Rafta / OduncVerildi / Onarimda: ";
    cin >> t->durum;
    
    cout << "Yeni Puan (Mevcut: " << t->puan << "): ";
    cin >> t->puan;

    string yeniBilgi = kayitDetayStr(t);
    log->logEkle("GUNCELLE", t->id, eskiBilgi, yeniBilgi);
    cout << "\n[OK] Guncelleme basariyla tamamlandi.\n";
}

void Liste::listeleZamanaGore() {
    if (!head) { cout << "\n[HATA] Kayit yok.\n"; return; }
    
    vector<Kayit*> vec;
    Kayit* t = head;
    while(t) {
        vec.push_back(t);
        t = t->next;
    }
    
    sort(vec.begin(), vec.end(), [](Kayit* a, Kayit* b) {
        return a->eklenmeTarihi > b->eklenmeTarihi;
    });
    
    cout << "\n================== ZAMAN DAMGASINA GORE LISTE (EN YENI ILK) ==================\n";
    cout << left << setw(6) << "ID" << setw(25) << "KITAP ADI" << setw(20) << "EKLENME TARIHI" << endl;
    cout << string(60, '-') << endl;
    for(auto k : vec) {
        cout << left << setw(6) << k->id << setw(25) << k->kitapAdi.substr(0,22) << setw(20) << k->eklenmeTarihi << endl;
    }
    cout << "================================================================================\n";
}

void Liste::listele() {
    if(!head) { cout << "\n[HATA] Envanter bos.\n"; return; }
    cout << "\n============================= KAMU KUTUPHANESI ENVANTERI =============================\n";
    cout << left << setw(6) << "ID" << setw(22) << "KITAP ADI" << setw(18) << "YAZAR" 
         << setw(14) << "KATEGORI" << setw(10) << "SAYFA" << setw(14) << "ERISIM" 
         << setw(12) << "TESLIM" << setw(10) << "DURUM" << "PUAN\n";
    cout << string(130, '-') << endl;
    Kayit* t = head;
    while(t) {
        cout << left << setw(6) << t->id << setw(22) << t->kitapAdi.substr(0,20) 
             << setw(18) << t->yazar.substr(0,16) << setw(14) << t->kategori.substr(0,12)
             << setw(10) << t->sayfaSayisi << setw(14) << t->erisim
             << setw(12) << t->teslimSuresi << setw(10) << t->durum << t->puan << endl;
        t = t->next;
    }
    cout << "========================================================================================\n";
}

int Liste::toplamKayit() {
    int say = 0;
    Kayit* t = head;
    while(t) { say++; t = t->next; }
    return say;
}

void Liste::siralaSayfayaGore() {
    if(!head || !head->next) { 
        cout << "\n[HATA] Yeterli kayit yok.\n"; 
        return; 
    }
    
    vector<Kayit*> vec;
    Kayit* t = head;
    while(t) {
        vec.push_back(t);
        t = t->next;
    }
    
    sort(vec.begin(), vec.end(), [](Kayit* a, Kayit* b) {
        return a->sayfaSayisi < b->sayfaSayisi;
    });
    
    cout << "\n================== SAYFA SAYISINA GORE LISTE (KUCUKTEN BUYUGE) ==================\n";
    cout << left << setw(6) << "ID" << setw(30) << "KITAP ADI" << setw(15) << "YAZAR" << "SAYFA SAYISI\n";
    cout << string(75, '-') << endl;
    for(auto k : vec) {
        cout << left << setw(6) << k->id << setw(30) << k->kitapAdi.substr(0,28) 
             << setw(15) << k->yazar.substr(0,13) << k->sayfaSayisi << endl;
    }
    cout << "===================================================================================\n";
}

void Liste::enEskiOnKayit() {
    if (!head) { cout << "\n[HATA] Kayit yok.\n"; return; }
    
    vector<Kayit*> vec;
    Kayit* t = head;
    while(t) {
        vec.push_back(t);
        t = t->next;
    }
    
    sort(vec.begin(), vec.end(), [](Kayit* a, Kayit* b) {
        return a->eklenmeTarihi < b->eklenmeTarihi;
    });
    
    cout << "\n================== EN ESKI 10 KITAP ==================\n";
    int limit = min(10, (int)vec.size());
    cout << left << setw(6) << "ID" << setw(30) << "KITAP ADI" << setw(20) << "EKLENME TARIHI" << endl;
    cout << string(60, '-') << endl;
    for(int i = 0; i < limit; i++) {
        cout << left << setw(6) << vec[i]->id << setw(30) << vec[i]->kitapAdi.substr(0,28) 
             << setw(20) << vec[i]->eklenmeTarihi << endl;
    }
    cout << "=======================================================\n";
}

void Liste::kritikNotEkle(int id, string n) {
    Kayit* t = head;
    while(t && t->id != id) t = t->next;
    if(t) {
        string eskiBilgi = kayitDetayStr(t);
        t->kritikNot = n;
        string yeniBilgi = kayitDetayStr(t);
        log->logEkle("GUNCELLE", id, eskiBilgi, yeniBilgi);
        cout << "\n[OK] Kritik not kaydedildi.\n";
    } else cout << "\n[HATA] Kayit bulunamadi.\n";
}

void Liste::kritikListele() {
    if(!head) { cout << "\n[HATA] Kayit yok.\n"; return; }
    Kayit* t = head;
    bool bulundu = false;
    cout << "\n================== KRITIK NOTU OLAN KAYITLAR ==================\n";
    while(t) {
        if(!t->kritikNot.empty()) {
            cout << "ID:" << t->id << " | " << t->kitapAdi << " | Yazar: " << t->yazar << endl;
            cout << "     Not: " << t->kritikNot << endl;
            bulundu = true;
        }
        t = t->next;
    }
    if(!bulundu) cout << "Kritik notu olan kayit yok.\n";
    cout << "=================================================================\n";
}

void Liste::idIleAra(int id) {
    Kayit* t = head;
    while(t && t->id != id) t = t->next;
    if(t) {
        cout << "\n================== KITAP DETAYI (ID:" << id << ") ==================\n";
        cout << "Kitap Adi      : " << t->kitapAdi << endl;
        cout << "Yazar          : " << t->yazar << endl;
        cout << "Kategori       : " << t->kategori << endl;
        cout << "Sayfa Sayisi   : " << t->sayfaSayisi << endl;
        cout << "Eklenme Tarihi : " << t->eklenmeTarihi << endl;
        cout << "Erisim         : " << t->erisim << endl;
        cout << "Teslim Suresi  : " << t->teslimSuresi << endl;
        cout << "Durum          : " << t->durum << endl;
        cout << "Puan           : " << t->puan << endl;
        cout << "Kritik Not     : " << (t->kritikNot.empty() ? "Yok" : t->kritikNot) << endl;
        cout << "===============================================================\n";
    } else {
        cout << "\n[HATA] ID " << id << " bulunamadi.\n";
    }
}

// ===== MODÜL 3: DETAYLI ARAMA ======
void Liste::detayliArama(string anahtarKelime) {
    Kayit* t = head;
    bool bulundu = false;
    cout << "\n--- '" << anahtarKelime << "' Icin Arama Sonuclari ---" << endl;
    while (t) {
        // Kitap adı veya yazar içinde aranan kelime var mı diye bakar
        if (t->kitapAdi.find(anahtarKelime) != string::npos || t->yazar.find(anahtarKelime) != string::npos) {
            cout << "[ID:" << t->id << "] " << t->kitapAdi << " - " << t->yazar << " (" << t->kategori << ")" << endl;
            bulundu = true;
        }
        t = t->next;
    }
    if (!bulundu) cout << "Eslesen kayit bulunamadi." << endl;
}

// ====== MODÜL 4: İSTATİSTİK VE RAPOR ======
void Liste::istatistikRaporu() {
    if (!head) { cout << "Veri yok, istatistik hesaplanamaz.\n"; return; }

    int toplam = 0, toplamSayfa = 0;
    double toplamPuan = 0;
    // Kategorileri saymak için basit bir mantık
    Kayit* t = head;
    while (t) {
        toplam++;
        toplamSayfa += t->sayfaSayisi;
        toplamPuan += t->puan;
        t = t->next;
    }

    cout << "\n========== KUTUPHANE ANALIZ RAPORU ==========\n";
    cout << "Toplam Kitap Sayisi      : " << toplam << endl;
    cout << "Ortalama Sayfa Sayisi    : " << (double)toplamSayfa / toplam << endl;
    cout << "Genel Puan Ortalamasi    : " << toplamPuan / toplam << endl;
    cout << "=============================================\n";
}




Liste::~Liste() {
    while(head) {
        Kayit* t = head;
        head = head->next;
        delete t;
    }
}

