#include <iostream>
#include <limits>
#include "../include/LogList.h"
#include "../include/Liste.h"
#include "../include/Tree.h"
#include "../include/Hash.h"
#include "../include/Modul7_8.h"
using namespace std;

int main()
{
    LogList log;
    Liste liste(&log);
    Tree agacAnaliz;
    Hash hashAnaliz;
    int secim;

    cout << "\n============================================\n";
    cout << "   KAMU KUTUPHANESI YONETIM SISTEMI\n";
    cout << "============================================\n";

    do
    {
        cout << "\n============================================\n";
        cout << "1  - Kitap Ekle\n";
        cout << "2  - ID ile Sil\n";
        cout << "3  - ID ile Guncelle (Tum Alanlar)\n";
        cout << "4  - Kitap Adina Gore Guncelle\n";
        cout << "5  - Envanter Listele\n";
        cout << "6  - Zaman Damgasina Gore Listele\n";
        cout << "7  - Sayfa Sayisina Gore Sirala\n";
        cout << "8  - En Eski 10 Kayit\n";
        cout << "9  - Kritik Not Ekle\n";
        cout << "10 - Kritik Kayitlari Listele\n";
        cout << "11 - ID ile Ara (Tum Bilgiler)\n";
        cout << "12 - Toplam Kayit Sayisi\n";
        cout << "13 - Tum Loglari Goster (Tum Alanlar)\n";
        cout << "14 - ID'ye Gore Log Sorgula\n";
        cout << "15 - Tarih Araligina Gore Log Sorgula\n";
        cout << "16 - Islem Turune Gore Log Sorgula\n";
        cout << "17 - Istatistik Raporu\n";
        cout << "18 - Detayli Arama (Kitap/Yazar)\n";       // MOD�L 3: Arama ve Filtreleme Sistemi
        cout << "19 - Karar Destek ve Istatistik Raporu\n"; // MOD�L 4: Veri Analizi ve �statistiksel Kar��la�t�rma
        cout << "20 - Test Kayitlarini Otomatik Yukle\n";   // Y�nerge Genel �steri (H�zl� Veri Giri�i)
        cout << "21 - Verileri Agac Yapisina Aktar (Modul 5)\n";
        cout << "22 - Agac Yapisindaki Kitaplari Listele (Inorder)\n";
        cout << "23 - Agac Yuksekligi ve Performans Analizi\n";
        cout << "24 - Belirli Tarihten Sonraki Kayitlari Filtrele\n";
        cout << "25 - Verileri Hash Tablosuna Aktar (Modul 6)\n";
        cout << "26 - Hash Tablosunda ID ile Puan Sorgula\n";
        cout << "27 - Hash Performans ve Doluluk Analizi\n";
        cout << "28 - Frekans Analizi (Modul 7.1)\n";
        cout << "29 - Huffman Kod Uretimi ve Boyut (Modul 7.2)\n";
        cout << "30 - LZW Kod Uretimi ve Boyut (Modul 7.3)\n";
        cout << "31 - Shannon-Fano Kod Uretimi ve Boyut (Modul 7.4)\n";
        cout << "32 - Sikistirma Oranlari Karsilastirmasi (Modul 7.5)\n";
        cout << "33 - Son 10 Erisilen Kayit (Modul 8.1)\n";
        cout << "34 - Linear vs Binary Search Karsilastirmasi (Modul 8.2)\n";
        cout << "35 - Modul Calisma Sureleri Analizi (Modul 8.3)\n";
        cout << "36 - Ortalama Islem Suresi Hesapla (Modul 8.4)\n";
        cout << "37 - Sistem Optimizasyon Onerisi (Modul 8.5)\n";
        cout << "0  - Cikis\n";
        cout << "--------------------------------------------\n";
        cout << "Seciminiz: ";

        if (!(cin >> secim))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[HATA] Lutfen gecerli bir sayi girin!\n";
            continue;
        }

        switch (secim)
        {
        case 1:
            liste.kullaniciKayitEkle();
            break;
        case 2:
        {
            int id;
            cout << "Silinecek ID: ";
            cin >> id;
            liste.sil(id);
            break;
        }
        case 3:
        {
            int id;
            cout << "Guncellenecek ID: ";
            cin >> id;
            liste.guncelle(id);
            break;
        }
        case 4:
        {
            string arananKitap;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Guncellenecek Kitap Adi: ";
            getline(cin, arananKitap);
            liste.basligaGoreGuncelle(arananKitap);
            break;
        }
        case 5:
            liste.listele();
            break;
        case 6:
            liste.listeleZamanaGore();
            break;
        case 7:
            liste.siralaSayfayaGore();
            break;
        case 8:
            liste.enEskiOnKayit();
            break;
        case 9:
        {
            int id;
            string n;
            cout << "ID: ";
            cin >> id;
            cin.ignore();
            cout << "Kritik Not: ";
            getline(cin, n);
            liste.kritikNotEkle(id, n);
            break;
        }
        case 10:
            liste.kritikListele();
            break;
        case 11:
        {
            int id;
            cout << "Aranacak ID: ";
            cin >> id;
            liste.idIleAra(id);
            break;
        }
        case 12:
            cout << "\n Toplam kayit sayisi: " << liste.toplamKayit() << endl;
            break;
        case 13:
            log.tumLoglar();
            break;
        case 14:
        {
            int id;
            cout << "Sorgulanacak ID: ";
            cin >> id;
            log.idyeGore(id);
            break;
        }
        case 15:
        {
            string bas, bit;
            cin.ignore();
            cout << "Baslangic (YYYY-MM-DD HH:MM:SS): ";
            getline(cin, bas);
            cout << "Bitis(YYYY-MM-DD HH:MM:SS): ";
            getline(cin, bit);
            log.tarihAraliginaGore(bas, bit);
            break;
        }
        case 16:
        {
            string tur;
            cout << "Islem Turu (EKLE/SIL/GUNCELLE): ";
            cin >> tur;
            log.islemTuruneGore(tur);
            break;
        }
        case 17:
            log.rapor();
            break;
        case 18:
        {
            string kelime;
            cout << "Aranacak kelime (Kitap adi veya Yazar): ";
            cin.ignore();
            getline(cin, kelime);
            liste.detayliArama(kelime);
            break;
        }
        case 19:
        {
            liste.istatistikRaporu();
            break;
        }
        case 20:
        {
            liste.testKayitlariEkle();
            break;
        }
            // MODUL 5: TREE (AKILLI FILTRELEME) ISLEMLERI[cite: 2]
        case 21:
            agacAnaliz.listeAktar(&liste);
            cout << "[OK] Veriler bagli listeden agac yapisina aktarildi.\n";
            break;
        case 22:
            agacAnaliz.kitaplariGoster();
            break;
        case 23:
            cout << "\nAgac Yuksekligi (Performans): " << agacAnaliz.agacYuksekligi() << endl;
            break;
        case 24:
        {
            string tarih;
            cout << "Analiz icin esik tarih girin (YYYY-MM-DD): ";
            cin >> tarih;
            agacAnaliz.tarihAnalizi(tarih, true); // Belirtilen tarihten sonrasini filtreler[cite: 2]
            break;
        }

            // MODUL 6: HASH (HIZLI ANALIZ MOTORU) ISLEMLERI[cite: 2]
        case 25:
            hashAnaliz.tabloyuDoldur(&liste);
            cout << "[OK] Veriler hash tablosuna yerlestirildi.\n";
            break;
        case 26:
        {
            int id;
            cout << "Sorgulanacak Kitap ID: ";
            cin >> id;
            double p = hashAnaliz.idyeGorePuanBul(id);
            if (p != -1)
                cout << "ID: " << id << " -> Kitap Puani: " << p << endl;
            else
                cout << "[!] Bu ID Hash tablosunda bulunamadi.\n";
            break;
        }
        case 27:
            hashAnaliz.dolulukAnalizi(); // Carpisma ve Load Factor analizi raporlar[cite: 2]
            break;
        case 28:
        {
            VeriSikistirma m7(liste.getHead());
            m7.frekansAnalizi();
            break;
        }
        case 29:
        {
            VeriSikistirma m7(liste.getHead());
            int orijinalBoyut = 0;
            Kayit *gecici = liste.getHead();
            while (gecici != NULL)
            {
                orijinalBoyut += gecici->kitapAdi.length() + gecici->yazar.length() + gecici->kategori.length();
                gecici = gecici->next;
            }
            if (orijinalBoyut == 0)
                orijinalBoyut = 1;

            int sikistirilmis = m7.huffmanSikistirma();
            int tasarruf = 100 - ((sikistirilmis * 100) / orijinalBoyut);

            cout << "Orijinal: " << orijinalBoyut << " Byte -> Huffman Sonrasi: "
                 << sikistirilmis << " Byte -> %" << tasarruf << " tasarruf.\n";
            break;
        }
        case 30:
        {
            VeriSikistirma m7(liste.getHead());
            int orijinalBoyut = 0;
            Kayit *gecici = liste.getHead();
            while (gecici != NULL)
            {
                orijinalBoyut += gecici->kitapAdi.length() + gecici->yazar.length() + gecici->kategori.length();
                gecici = gecici->next;
            }
            if (orijinalBoyut == 0)
                orijinalBoyut = 1;

            int sikistirilmis = m7.lzwSikistirma();
            int tasarruf = 100 - ((sikistirilmis * 100) / orijinalBoyut);

            cout << "Orijinal: " << orijinalBoyut << " Byte -> LZW Sonrasi: "
                 << sikistirilmis << " Byte -> %" << tasarruf << " tasarruf.\n";
            break;
        }
        case 31:
        {
            VeriSikistirma m7(liste.getHead());
            int orijinalBoyut = 0;
            Kayit *gecici = liste.getHead();
            while (gecici != NULL)
            {
                orijinalBoyut += gecici->kitapAdi.length() + gecici->yazar.length() + gecici->kategori.length();
                gecici = gecici->next;
            }
            if (orijinalBoyut == 0)
                orijinalBoyut = 1;

            int sikistirilmis = m7.shannonFanoSikistirma();
            int tasarruf = 100 - ((sikistirilmis * 100) / orijinalBoyut);

            cout << "Orijinal: " << orijinalBoyut << " Byte -> Shannon-Fano Sonrasi: "
                 << sikistirilmis << " Byte -> %" << tasarruf << " tasarruf.\n";
            break;
        }
        case 32:
        {
            VeriSikistirma m7(liste.getHead());
            m7.oranKarsilastir();
            break;
        }
        case 33:
        {
            PerformansAnalizi m8(liste.getHead());
            m8.sonErisilenleriListele();
            break;
        }
        case 34:
        {
            PerformansAnalizi m8(liste.getHead());
            m8.aramaPerformansiKarsilastir();
            break;
        }
        case 35:
        {
            PerformansAnalizi m8(liste.getHead());
            m8.modulCalismaSureleri();
            break;
        }
        case 36:
        {
            PerformansAnalizi m8(liste.getHead());
            m8.ortalamaSureHesapla();
            break;
        }
        case 37:
        {
            PerformansAnalizi m8(liste.getHead());
            m8.enHizliYapiOnerisi();
            break;
        }
        case 0:
            cout << "\n Sistem kapatiliyor...\n";
            break;
        default:
            cout << "\n[HATA] Gecersiz secim!\n";
        }
    } while (secim != 0);

    return 0;
}