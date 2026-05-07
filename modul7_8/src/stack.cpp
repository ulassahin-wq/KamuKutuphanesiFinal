#include "Stack.h"

// Modül 3: Yeni aramayý yýðýnýn en üstüne ekler (Push)
void Stack::push(string aramaKelimesi) {
    StackNode* newNode = new StackNode{ aramaKelimesi, top };
    top = newNode;
}

string Stack::pop() {
    if (isEmpty()) return "";
    StackNode* temp = top;
    string veri = temp->veri;
    top = top->next;
    delete temp;
    return veri;
}

// Modül 3: Arama geçmiþini LIFO Last in First Out (Son giren ilk çýkar) mantýðýyla (Sondan baþa) listeler
void Stack::gecmisiListele() {
    if (isEmpty()) {
        cout << "\n[!] Henuz bir arama yapilmamis.\n";
        return;
    }
    cout << "\n--- SON ARAMALAR (Stack) ---\n";
    StackNode* temp = top;
    int sayac = 1;
    while (temp) {
        cout << sayac++ << ". " << temp->veri << endl;
        temp = temp->next;
    }
    cout << "----------------------------\n";
}

Stack::~Stack() {
    while (!isEmpty()) pop();
}