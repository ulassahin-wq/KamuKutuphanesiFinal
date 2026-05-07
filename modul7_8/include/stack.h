/* * MODÜL 3: ARAMA VE FÝLTRELEME SÝSTEMÝ
 * Veri Yapýsý: Stack (Yýðýn - LIFO)
 * Amaç: Kullanýcýnýn yaptýðý aramalarý geçmiþte tutmak.
 */
#ifndef STACK_H
#define STACK_H

#include <string>
#include <iostream>

using namespace std;

struct StackNode {
    string veri;
    StackNode* next;
};

class Stack {
private:
    StackNode* top;
public:
    Stack() : top(nullptr) {}
    ~Stack();
    void push(string aramaKelimesi); // Arama geçmiþine ekle
    string pop();                   // Son aramayý çýkar
    void gecmisiListele();          // Tüm geçmiþi göster
    bool isEmpty() { return top == nullptr; }
};

#endif
