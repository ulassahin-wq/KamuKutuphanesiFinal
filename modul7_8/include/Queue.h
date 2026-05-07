/* * MODÜL 4: KÜTÜPHANE TALEP YÖNETÝMÝ
 * Veri Yapýsý: Queue (Kuyruk - FIFO)
 * Amaç: Yeni kitap baðýþ/satýn alma taleplerini sýraya dizmek.
 */
#ifndef QUEUE_H
#define QUEUE_H

#include <string>
#include <iostream>

using namespace std;

struct QueueNode {
    string kitapAdi;
    string yazar;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* front, * rear;
public:
    Queue() : front(nullptr), rear(nullptr) {}
    ~Queue();
    void enqueue(string ad, string yzr); // Kuyruða talep ekle
    void dequeue();                     // Ýlk talebi iþle (Sil/Onayla)
    void talepleriListele();            // Bekleyenleri gör
    bool isEmpty() { return front == nullptr; }
};

#endif
