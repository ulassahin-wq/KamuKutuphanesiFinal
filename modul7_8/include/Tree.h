#ifndef TREE_H
#define TREE_H

#include "Liste.h"
#include <string>

using namespace std;

// Modul 5: Agac yapisinda her bir dugumu temsil eden struct yapisi
struct TreeNode {
    Kayit* veri;        // Modul 1'deki ana listedeki kayitlara ulasmak icin pointer
    TreeNode* left;     // Sol alt dal (ID'si kucuk olanlar buraya)
    TreeNode* right;    // Sag alt dal (ID'si buyuk olanlar buraya)
};

class Tree {
private:
    TreeNode* root;     

    // Recursive (ozyinelemeli) ekleme fonksiyonu: Veriyi dogru dala yerlestirir
    TreeNode* ekle(TreeNode* node, Kayit* k);

    // Inorder gezinti: Kitaplari ID sirasina gore kucukten buyuge siralamak icin 
    void listeleInorder(TreeNode* node);

    // Agac derinligini olcer: Performans analizi yapmak için 
    int yukseklikHesapla(TreeNode* node);

public:
    // Baslangicta agac bos olarak olusturulur
    Tree() : root(nullptr) {}

    // Modul 1'deki bagli listede duran tum verileri tek tek agac yapisina kopyalar
    void listeAktar(Liste* liste);

    // Inorder siralamayla tum kitaplari ekrana basar 
    void kitaplariGoster();

    // Agacin toplam derinligini dondurur
    int agacYuksekligi();

    // Girilen tarihe gore filtreleme yapar
    void tarihAnalizi(string tarih, bool sonrasi);
};

#endif