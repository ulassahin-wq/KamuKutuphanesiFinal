#ifndef LOGLIST_H
#define LOGLIST_H

#include <iostream>
#include <string>
#include <map>
using namespace std;

struct LogNode {
    string tur;     // EKLE, SIL, GUNCELLE
    int id;
    string zaman;
    string onceki;
    string yeni;
    LogNode* next;
    LogNode* prev;
};

class LogList {
private:
    LogNode* head;

public:
    LogList();
    ~LogList();
    
    void logEkle(string tur, int id, string onceki, string yeni);
    void tumLoglar();
    void idyeGore(int id);
    void tarihAraliginaGore(string baslangic, string bitis);
    void islemTuruneGore(string tur);
    void rapor();
};

#endif