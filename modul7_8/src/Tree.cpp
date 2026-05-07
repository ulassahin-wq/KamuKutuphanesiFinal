#include "../include/Tree.h"
#include <iostream>

using namespace std;

// Yeni bir kitap kaydını ağaçtaki doğru konuma yerleştiren  yardımcı fonksiyon
TreeNode* Tree::ekle(TreeNode* node, Kayit* k) {
    // Eğer bulunduğumuz dal boşsa, yeni düğümü buraya oluşturup bağlıyoruz
    if (node == nullptr) {
        return new TreeNode{ k, nullptr, nullptr };
    }
    // ID küçükse sol dala, büyükse sağ dala giderek ağaç yapısını oluşturuyoruz
    if (k->id < node->veri->id) {
        node->left = ekle(node->left, k);
    }
    else {
        node->right = ekle(node->right, k);
    }
    return node;
}

// Bağlı listedeki tüm verileri tek tek gezerek ağaç yapısına aktaran ana fonksiyon
void Tree::listeAktar(Liste* liste) {
    Kayit* t = liste->getHead(); // Listenin başından başlıyoruz
    while (t != nullptr) {
        root = ekle(root, t);    // Her bir liste elemanını ağaca ekliyoruz
        t = t->next;             // Bir sonraki liste elemanına geçiyoruz
    }
}

// Ağacı sol-kök-sağ yöntemiyle gezerek verileri ID sırasına göre ekrana basan fonksiyon
void Tree::listeleInorder(TreeNode* node) {
    if (node == nullptr) return;

    listeleInorder(node->left); // Önce sol taraf (küçükler)
    cout << "ID: " << node->veri->id << " | Kitap: " << node->veri->kitapAdi << endl;
    listeleInorder(node->right); // Sonra sağ taraf (büyükler)
}

// Kullanıcının menüden çağıracağı sıralı listeleme arayüzü
void Tree::kitaplariGoster() {
    cout << "\n--- AGAC YAPISI (INORDER SIRALI LISTE) ---\n";
    listeleInorder(root);
}

// Ağacın en derin noktasını hesaplayarak yapının performansını ölçen fonksiyon
int Tree::yukseklikHesapla(TreeNode* node) {
    if (node == nullptr) return 0;

    // Her iki dalın derinliğini ayrı ayrı hesaplayıp en uzun olanı seçiyoruz
    int sol = yukseklikHesapla(node->left);
    int sag = yukseklikHesapla(node->right);

    return (sol > sag ? sol : sag) + 1;
}

// Dışarıdan yükseklik değerine erişimi sağlayan fonksiyon
int Tree::agacYuksekligi() {
    return yukseklikHesapla(root);
}

// Ağaç üzerinde özyinelemeli (recursive) olarak tarih taraması yapan yardımcı fonksiyon
void tarihGezinti(TreeNode* node, string esikTarih, bool sonrasi) {
    if (node == nullptr) return;

    // Önce sol dalı kontrol et
    tarihGezinti(node->left, esikTarih, sonrasi);

    // Tarih karşılaştırması: esikTarih "2000-01-01" gibi gelir
    // string karşılaştırması YYYY-MM-DD formatında doğru çalışır
    if (sonrasi) {
        if (node->veri->eklenmeTarihi >= esikTarih) {
            cout << "ID: " << node->veri->id << " | Tarih: " << node->veri->eklenmeTarihi << " | Kitap: " << node->veri->kitapAdi << endl;
        }
    }
    else {
        if (node->veri->eklenmeTarihi < esikTarih) {
            cout << "ID: " << node->veri->id << " | Tarih: " << node->veri->eklenmeTarihi << " | Kitap: " << node->veri->kitapAdi << endl;
        }
    }

    // Sonra sağ dalı kontrol et
    tarihGezinti(node->right, esikTarih, sonrasi);
}

// Kullanıcının girdiği tarihe göre ağacı filtreleyen ana fonksiyon
void Tree::tarihAnalizi(string tarih, bool sonrasi) {
    cout << "\n--- TARIH ANALIZI: " << tarih << (sonrasi ? " SONRASI ---" : " ONCESI ---") << endl;

    if (root == nullptr) {
        cout << "[UYARI] Agac bos! Once verileri aktarmalisiniz (Secenek 21)." << endl;
        return;
    }

    tarihGezinti(root, tarih, sonrasi);
    cout << "--------------------------------------------\n";
}