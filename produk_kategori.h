#ifndef PRODUK_KATEGORI_H_INCLUDED
#define PRODUK_KATEGORI_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

// 1. Tipe Data Informasi/ Infotype:
struct Produk {
    string idProduk;
    string namaProduk;
    int harga;
    int unitTerjual; // Kami buat untuk membantu fungsionalitas khusus #1
};

struct Kategori {
    string idKategori;
    string namaKategori;
};

// 2. Pointer / Address
typedef struct elmProduk *adrProduk;
typedef struct elmKategori *adrKategori;
typedef struct elmRelasi *adrRelasi;

// Parent: Produk
struct elmProduk {
    Produk info;
    adrProduk next;
    adrProduk prev;
};

// Child: Kategori
struct elmKategori {
    Kategori info;
    adrKategori next;
    adrKategori prev;
};


// Relasi Terpisah - MLL-02
struct elmRelasi {
    adrProduk parent;
    adrKategori child;
    adrRelasi next;
    adrRelasi prev;
};

// Kumpulan List:
struct ListProduk {
    adrProduk first;
    adrProduk last;
};

struct ListKategori {
    adrKategori first;
    adrKategori last;
};

struct ListRelasi {
    adrRelasi first;
    adrRelasi last;
};

// Primitive (Create dan Alokasi)
void createListProduk(ListProduk &LP);
void createListKategori(ListKategori &LK);
void createListRelasi(ListRelasi &LR);

adrProduk alokasiProduk(Produk x);
adrKategori alokasiKategori(Kategori x);
adrRelasi alokasiRelasi(adrProduk P, adrKategori K);

void insertFirstProduk(ListProduk &LP, adrProduk P);
void insertLastKategori(ListKategori &LK, adrKategori K);
void insertLastRelasi(ListRelasi &LR, adrRelasi R);

adrProduk findProduk(ListProduk LP, string idProduk);
adrKategori findKategori(ListKategori LK, string idKategori);
adrRelasi findRelasi(ListRelasi LR, adrProduk P, adrKategori K);

void deleteRelasi(ListRelasi &LR, adrRelasi &R);
void deleteProduk(ListProduk &LP, ListRelasi &LR, string idProduk);
void deleteKategori(ListKategori &LK, ListRelasi &LR, string idKategori);

void showAllProdukWithKategori(ListProduk LP, ListRelasi LR);
void showAllKategoriWithProduk(ListKategori LK, ListRelasi LR);
int countKategoriOfProduk(ListRelasi LR, adrProduk P);
int countProdukOfKategori(ListRelasi LR, adrKategori K);
void analitikPenjualan(ListKategori LK, ListRelasi LR);

#endif // PRODUK_KATEGORI_H_INCLUDED
