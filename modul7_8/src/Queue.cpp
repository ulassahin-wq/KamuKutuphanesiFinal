#include "Queue.h"

void Queue::enqueue(string ad, string yzr) {
    QueueNode* newNode = new QueueNode{ ad, yzr, nullptr };
    if (rear == nullptr) {
        front = rear = newNode;
        return;
    }
    rear->next = newNode;
    rear = newNode;
    cout << "[!] Talep kuyruga alindi: " << ad << endl;
}

void Queue::dequeue() {
    if (isEmpty()) return;
    QueueNode* temp = front;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    cout << "[OK] Talep islendi: " << temp->kitapAdi << endl;
    delete temp;
}

void Queue::talepleriListele() {
    if (isEmpty()) {
        cout << "\n[!] Bekleyen kitap talebi yok.\n";
        return;
    }
    cout << "\n--- BEKLEYEN KITAP TALEPLERI (Queue) ---\n";
    QueueNode* temp = front;
    while (temp) {
        cout << "-> " << temp->kitapAdi << " (" << temp->yazar << ")" << endl;
        temp = temp->next;
    }
}

Queue::~Queue() {
    while (!isEmpty()) dequeue();
}