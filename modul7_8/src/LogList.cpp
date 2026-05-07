#include "../include/LogList.h"
#include <ctime>
#include <iomanip>

using namespace std;

// getCurrentDateTime artık burada TANIMLANMIYOR, sadece kullanılıyor
extern string getCurrentDateTime();

LogList::LogList() : head(nullptr) {}

void LogList::logEkle(string tur, int id, string onceki, string yeni) {
    LogNode* n = new LogNode{tur, id, getCurrentDateTime(), onceki, yeni, nullptr, nullptr};

    if (!head) {
        head = n;
        n->next = n;
        n->prev = n;
    } else {
        LogNode* tail = head->prev;
        tail->next = n;
        n->prev = tail;
        n->next = head;
        head->prev = n;
    }
}

void LogList::tumLoglar() {
    if (!head) { cout << "Henuz log kaydi yok.\n"; return; }
    LogNode* curr = head->prev;
    cout << "\n================== OPERASYON GUNLUGU (EN YENI ILK) ==================\n";
    do {
        cout << "[" << curr->zaman << "] " << left << setw(12) << curr->tur 
             << " ID:" << setw(5) << curr->id << " | \n";
        cout << "     Eski: " << curr->onceki << "\n";
        cout << "     Yeni: " << curr->yeni << "\n";
        cout << "-------------------------------------------------------------\n";
        curr = curr->prev;
    } while (curr != head->prev);
    cout << "======================================================================\n";
}

void LogList::idyeGore(int id) {
    if (!head) { cout << "Log bos.\n"; return; }
    LogNode* curr = head;
    bool bulundu = false;
    cout << "\n================== ID " << id << " ILE ILGILI ISLEMLER ==================\n";
    do {
        if (curr->id == id) {
            cout << "[" << curr->zaman << "] " << curr->tur << "\n";
            cout << "     Eski: " << curr->onceki << "\n";
            cout << "     Yeni: " << curr->yeni << "\n";
            cout << "-------------------------------------------------------------\n";
            bulundu = true;
        }
        curr = curr->next;
    } while (curr != head);
    if (!bulundu) cout << id << " ID'li islem bulunamadi.\n";
    cout << "======================================================================\n";
}

void LogList::tarihAraliginaGore(string baslangic, string bitis) {
    if (!head) { cout << "Log bos.\n"; return; }
    LogNode* curr = head;
    bool bulundu = false;
    cout << "\n================== TARIH ARALIGI (" << baslangic << " - " << bitis << ") ==================\n";
    do {
        if(curr->zaman >= baslangic && curr->zaman <= bitis) {
            cout << "[" << curr->zaman << "] " << curr->tur << " ID:" << curr->id << "\n";
            cout << "     Eski: " << curr->onceki << "\n";
            cout << "     Yeni: " << curr->yeni << "\n";
            cout << "-------------------------------------------------------------\n";
            bulundu = true;
        }
        curr = curr->next;
    } while(curr != head);
    if(!bulundu) cout << "Bu tarih araliginda kayit yok.\n";
    cout << "==================================================================================\n";
}

void LogList::islemTuruneGore(string tur) {
    if (!head) { cout << "Log bos.\n"; return; }
    LogNode* curr = head;
    bool bulundu = false;
    cout << "\n================== ISLEM TURU: " << tur << " ==================\n";
    do {
        if(curr->tur == tur) {
            cout << "[" << curr->zaman << "] ID:" << curr->id << "\n";
            cout << "     Eski: " << curr->onceki << "\n";
            cout << "     Yeni: " << curr->yeni << "\n";
            cout << "-------------------------------------------------------------\n";
            bulundu = true;
        }
        curr = curr->next;
    } while(curr != head);
    if(!bulundu) cout << tur << " turunde islem bulunamadi.\n";
    cout << "================================================================\n";
}

void LogList::rapor() {
    if (!head) { cout << "Raporlanacak veri yok.\n"; return; }
    int e=0, s=0, g=0;
    map<string, int> kritikAnaliz;
    LogNode* curr = head;
    
    do {
        if (curr->tur == "EKLE") e++;
        else if (curr->tur == "SIL") s++;
        else if (curr->tur == "GUNCELLE") {
            g++;
            if (curr->onceki != curr->yeni) {
                kritikAnaliz["Kitap Bilgileri Guncellendi"]++;
            }
        }
        curr = curr->next;
    } while (curr != head);

    cout << "\n================== GUNLUK RAPORU ==================\n";
    cout << "| Toplam Ekleme     | " << e << " islem                    |\n";
    cout << "| Toplam Silme      | " << s << " islem                    |\n";
    cout << "| Toplam Guncelleme | " << g << " islem                    |\n";
    cout << "-------------------------------------------------\n";
    cout << "| KRITIK KAYIT ANALIZI                          |\n";
    for (auto& item : kritikAnaliz) {
        cout << "| " << left << setw(30) << item.first << " | " << item.second << " kez |\n";
    }
    cout << "=================================================\n";
}

LogList::~LogList() {
    if (!head) return;
    head->prev->next = nullptr;
    LogNode* curr = head;
    while (curr) {
        LogNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr;
}