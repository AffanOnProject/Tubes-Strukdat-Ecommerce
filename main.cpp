#include <iostream>
#include <string>
#include "produk_kategori.h"
#include "BST.h"

using namespace std;

// Helper UI murni memakai <iostream> & <string> (tanpa variabel global)
string repeatChar(char c, int count) {
    string s = "";
    int i = 0;
    while (i < count) {
        s += c;
        i++;
    }
    return s;
}

string padRight(string text, int width) {
    if ((int)text.length() > width) {
        return text.substr(0, width - 3) + "...";
    }
    return text + repeatChar(' ', width - (int)text.length());
}

void printHeader() {
    cout << "\n======================================================================" << endl;
    cout << "|         SISTEM MANAJEMEN KATALOG E-COMMERCE (MLL-02 & BST)         |" << endl;
    cout << "|              Topik 24 - Produk & Kategori Terintegrasi             |" << endl;
    cout << "======================================================================" << endl;
}

void printBanner(string judul) {
    cout << "\n+--------------------------------------------------------------------+" << endl;
    cout << "| " << padRight(judul, 66) << " |" << endl;
    cout << "+--------------------------------------------------------------------+" << endl;
}

void printStatus(string tipe, string pesan) {
    cout << "\n[" << tipe << "] " << pesan << endl;
}

// Visualisasi pohon BST di terminal dengan cabang
void printVisualBST(adrBST root, string prefix, bool isLeft) {
    if (root != NULL) {
        cout << prefix;
        if (isLeft) {
            cout << "|-- ";
        } else {
            cout << "\\-- ";
        }
        cout << "[" << root->info.idKategori << "] " << root->info.namaKategori << endl;

        string nextPrefix = prefix;
        if (isLeft) {
            nextPrefix += "|   ";
        } else {
            nextPrefix += "    ";
        }
        printVisualBST(root->left, nextPrefix, true);
        printVisualBST(root->right, nextPrefix, false);
    }
}

// Tampilan tabel rapi untuk Daftar Produk & Kategorinya
void tampilkanTabelProduk(ListProduk LP, ListRelasi LR) {
    cout << "+-----------+----------------------+------------+---------+---------------------+" << endl;
    cout << "| ID Produk | Nama Produk          | Harga (Rp) | Terjual | Kategori            |" << endl;
    cout << "+-----------+----------------------+------------+---------+---------------------+" << endl;

    adrProduk P = LP.first;
    if (P == NULL) {
        cout << "|                         (Belum ada data produk)                               |" << endl;
    }
    while (P != NULL) {
        string daftarKat = "";
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->parent == P) {
                if (daftarKat != "") {
                    daftarKat += ", ";
                }
                daftarKat += R->child->info.namaKategori;
            }
            R = R->next;
        }
        if (daftarKat == "") {
            daftarKat = "-";
        }

        cout << "| " << padRight(P->info.idProduk, 9)
             << " | " << padRight(P->info.namaProduk, 20)
             << " | " << padRight(to_string(P->info.harga), 10)
             << " | " << padRight(to_string(P->info.unitTerjual), 7)
             << " | " << padRight(daftarKat, 19) << " |" << endl;
        P = P->next;
    }
    cout << "+-----------+----------------------+------------+---------+---------------------+" << endl;
}

// Tampilan tabel rapi untuk Daftar Kategori & Produknya
void tampilkanTabelKategori(ListKategori LK, ListRelasi LR) {
    cout << "+-------------+----------------------+--------+-----------------------------------+" << endl;
    cout << "| ID Kategori | Nama Kategori        | Jml    | Daftar Produk                     |" << endl;
    cout << "+-------------+----------------------+--------+-----------------------------------+" << endl;

    adrKategori K = LK.first;
    if (K == NULL) {
        cout << "|                        (Belum ada data kategori)                              |" << endl;
    }
    while (K != NULL) {
        string daftarProd = "";
        int jml = 0;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->child == K) {
                if (daftarProd != "") {
                    daftarProd += ", ";
                }
                daftarProd += R->parent->info.namaProduk;
                jml++;
            }
            R = R->next;
        }
        if (daftarProd == "") {
            daftarProd = "(Kosong)";
        }

        cout << "| " << padRight(K->info.idKategori, 11)
             << " | " << padRight(K->info.namaKategori, 20)
             << " | " << padRight(to_string(jml), 6)
             << " | " << padRight(daftarProd, 33) << " |" << endl;
        K = K->next;
    }
    cout << "+-------------+----------------------+--------+-----------------------------------+" << endl;
}

void tambahRelasiDummy(ListProduk LP, ListKategori LK, ListRelasi &LR, string idProd, string idKat) {
    adrProduk P = findProduk(LP, idProd);
    adrKategori K = findKategori(LK, idKat);
    if (P != NULL && K != NULL && findRelasi(LR, P, K) == NULL) {
        insertLastRelasi(LR, alokasiRelasi(P, K));
    }
}

void loadDummyData(ListProduk &LP, ListKategori &LK, ListRelasi &LR, adrBST &rootKategori) {
    // 1. Insert 6 Kategori Dummy (urutan K03 dulu supaya BST seimbang)
    Kategori dataKat[6] = {
        {"K03", "Gaming"},
        {"K01", "Elektronik"},
        {"K05", "Komputer"},
        {"K02", "Aksesoris"},
        {"K04", "Audio"},
        {"K06", "Perkantoran"}
    };

    int i = 0;
    while (i < 6) {
        if (findKategori(LK, dataKat[i].idKategori) == NULL) {
            insertLastKategori(LK, alokasiKategori(dataKat[i]));
            insertBST(rootKategori, alokasiBST(dataKat[i]));
        }
        i++;
    }

    // 2. Insert 10 Produk Dummy
    Produk dataProd[10] = {
        {"P01", "Laptop Gaming ROG",   18500000, 12},
        {"P02", "Keyboard Mekanikal",   750000,  45},
        {"P03", "Mouse Wireless",       350000,  60},
        {"P04", "Monitor 24 Inch",     2400000,  18},
        {"P05", "Headset Gaming",       650000,  32},
        {"P06", "Webcam HD 1080p",      450000,  25},
        {"P07", "Kursi Ergonomis",     2100000,  10},
        {"P08", "SSD NVMe 1TB",        1250000,  40},
        {"P09", "Speaker Bluetooth",    550000,  28},
        {"P10", "Printer Inkjet",      1800000,  15}
    };

    int j = 0;
    while (j < 10) {
        if (findProduk(LP, dataProd[j].idProduk) == NULL) {
            insertFirstProduk(LP, alokasiProduk(dataProd[j]));
        }
        j++;
    }

    // 3. Hubungkan Relasi N-N (Produk <-> Kategori)
    // P01: Elektronik, Komputer, Gaming
    tambahRelasiDummy(LP, LK, LR, "P01", "K01");
    tambahRelasiDummy(LP, LK, LR, "P01", "K05");
    tambahRelasiDummy(LP, LK, LR, "P01", "K03");

    // P02: Elektronik, Gaming, Aksesoris, Komputer
    tambahRelasiDummy(LP, LK, LR, "P02", "K01");
    tambahRelasiDummy(LP, LK, LR, "P02", "K03");
    tambahRelasiDummy(LP, LK, LR, "P02", "K02");
    tambahRelasiDummy(LP, LK, LR, "P02", "K05");

    // P03: Aksesoris, Gaming, Komputer
    tambahRelasiDummy(LP, LK, LR, "P03", "K02");
    tambahRelasiDummy(LP, LK, LR, "P03", "K03");
    tambahRelasiDummy(LP, LK, LR, "P03", "K05");

    // P04: Elektronik, Komputer, Perkantoran
    tambahRelasiDummy(LP, LK, LR, "P04", "K01");
    tambahRelasiDummy(LP, LK, LR, "P04", "K05");
    tambahRelasiDummy(LP, LK, LR, "P04", "K06");

    // P05: Audio, Gaming, Aksesoris
    tambahRelasiDummy(LP, LK, LR, "P05", "K04");
    tambahRelasiDummy(LP, LK, LR, "P05", "K03");
    tambahRelasiDummy(LP, LK, LR, "P05", "K02");

    // P06: Elektronik, Aksesoris, Perkantoran
    tambahRelasiDummy(LP, LK, LR, "P06", "K01");
    tambahRelasiDummy(LP, LK, LR, "P06", "K02");
    tambahRelasiDummy(LP, LK, LR, "P06", "K06");

    // P07: Perkantoran
    tambahRelasiDummy(LP, LK, LR, "P07", "K06");

    // P08: Komputer, Elektronik
    tambahRelasiDummy(LP, LK, LR, "P08", "K05");
    tambahRelasiDummy(LP, LK, LR, "P08", "K01");

    // P09: Audio, Elektronik
    tambahRelasiDummy(LP, LK, LR, "P09", "K04");
    tambahRelasiDummy(LP, LK, LR, "P09", "K01");

    // P10: Perkantoran, Elektronik
    tambahRelasiDummy(LP, LK, LR, "P10", "K06");
    tambahRelasiDummy(LP, LK, LR, "P10", "K01");
}

int main() {
    ListProduk LP;
    ListKategori LK;
    ListRelasi LR;
    adrBST rootKategori;

    createListProduk(LP);
    createListKategori(LK);
    createListRelasi(LR);
    createTree(rootKategori);

    loadDummyData(LP, LK, LR, rootKategori);

    int pilihan = -1;
    while (pilihan != 0) {
        printHeader();
        cout << "| [ MLL: MANAJEMEN KATALOG ]      | [ BST: INDEKS & POHON KATEGORI ]   |" << endl;
        cout << "|  1. Tambah Kategori             |  10. Cari Kategori (Fast Search)   |" << endl;
        cout << "|  2. Tambah Produk (+Kategori)   |  11. Traversal (In/Pre/Post-Order) |" << endl;
        cout << "|  3. Hubungkan Produk-Kategori   |  12. Visualisasi & Statistik BST   |" << endl;
        cout << "|  4. Lihat Tabel Produk          |  13. Analitik Penjualan            |" << endl;
        cout << "|  5. Lihat Tabel Kategori        |                                    |" << endl;
        cout << "|  6. Cek Status Relasi           | [ KELUAR ]                         |" << endl;
        cout << "|  7. Putus Relasi                |  0. Tutup Aplikasi                 |" << endl;
        cout << "|  8. Hapus Produk                |                                    |" << endl;
        cout << "|  9. Hapus Kategori              |                                    |" << endl;
        cout << "======================================================================" << endl;
        cout << " >> Masukkan pilihan menu [0-13]: ";
        cin >> pilihan;

        if (pilihan == 1) {
            printBanner("TAMBAH KATEGORI BARU");
            Kategori kat;
            cout << " ID Kategori   : ";
            cin >> kat.idKategori;
            if (findKategori(LK, kat.idKategori) != NULL) {
                printStatus("GAGAL", "ID Kategori sudah terdaftar di sistem!");
            } else {
                cout << " Nama Kategori : ";
                cin.ignore();
                getline(cin, kat.namaKategori);

                insertLastKategori(LK, alokasiKategori(kat));
                insertBST(rootKategori, alokasiBST(kat));
                printStatus("OK", "Kategori '" + kat.namaKategori + "' berhasil disimpan ke MLL & BST.");
            }

        } else if (pilihan == 2) {
            printBanner("TAMBAH PRODUK BARU (WAJIB MIN. 1 KATEGORI)");
            Produk prod;
            cout << " ID Produk     : ";
            cin >> prod.idProduk;
            if (findProduk(LP, prod.idProduk) != NULL) {
                printStatus("GAGAL", "ID Produk sudah terdaftar di sistem!");
            } else {
                cout << " Nama Produk   : ";
                cin.ignore();
                getline(cin, prod.namaProduk);
                cout << " Harga (Rp)    : ";
                cin >> prod.harga;
                cout << " Unit Terjual  : ";
                cin >> prod.unitTerjual;

                adrProduk P = alokasiProduk(prod);
                insertFirstProduk(LP, P);

                char tambahLagi = 'y';
                while (tambahLagi == 'y' || tambahLagi == 'Y') {
                    string idKat;
                    cout << "\n -> Masukkan ID Kategori untuk produk ini: ";
                    cin >> idKat;

                    adrKategori K = findKategori(LK, idKat);
                    if (K == NULL) {
                        printStatus("INFO", "Kategori '" + idKat + "' belum ada. Silakan buat baru:");
                        Kategori katBaru;
                        katBaru.idKategori = idKat;
                        cout << "    Nama Kategori Baru: ";
                        cin.ignore();
                        getline(cin, katBaru.namaKategori);

                        K = alokasiKategori(katBaru);
                        insertLastKategori(LK, K);
                        insertBST(rootKategori, alokasiBST(katBaru));
                        printStatus("OK", "Kategori baru '" + katBaru.namaKategori + "' dibuat.");
                    }

                    if (findRelasi(LR, P, K) == NULL) {
                        insertLastRelasi(LR, alokasiRelasi(P, K));
                        printStatus("OK", "Terhubung dengan kategori: " + K->info.namaKategori);
                    } else {
                        printStatus("!", "Produk sudah terhubung dengan kategori tersebut.");
                    }

                    cout << "    Tambahkan kategori lain untuk produk ini? (y/n): ";
                    cin >> tambahLagi;
                }
            }

        } else if (pilihan == 3) {
            printBanner("HUBUNGKAN PRODUK KE KATEGORI");
            string idProd, idKat;
            cout << " ID Produk   : ";
            cin >> idProd;
            cout << " ID Kategori : ";
            cin >> idKat;

            adrProduk P = findProduk(LP, idProd);
            adrKategori K = findKategori(LK, idKat);

            if (P == NULL || K == NULL) {
                printStatus("GAGAL", "Produk atau Kategori tidak ditemukan.");
            } else if (findRelasi(LR, P, K) != NULL) {
                printStatus("!", "Relasi antara keduanya sudah terdaftar.");
            } else {
                insertLastRelasi(LR, alokasiRelasi(P, K));
                printStatus("OK", P->info.namaProduk + " berhasil masuk ke " + K->info.namaKategori + ".");
            }

        } else if (pilihan == 4) {
            printBanner("DAFTAR KATALOG PRODUK");
            tampilkanTabelProduk(LP, LR);

        } else if (pilihan == 5) {
            printBanner("DAFTAR KATEGORI & ISI PRODUK");
            tampilkanTabelKategori(LK, LR);

        } else if (pilihan == 6) {
            printBanner("CEK STATUS RELASI");
            string idProd, idKat;
            cout << " ID Produk   : ";
            cin >> idProd;
            cout << " ID Kategori : ";
            cin >> idKat;

            adrProduk P = findProduk(LP, idProd);
            adrKategori K = findKategori(LK, idKat);
            if (P != NULL && K != NULL && findRelasi(LR, P, K) != NULL) {
                printStatus("TERHUBUNG", P->info.namaProduk + " termasuk dalam " + K->info.namaKategori + ".");
            } else {
                printStatus("TIDAK ADA", "Produk dan Kategori tersebut tidak saling berelasi.");
            }

        } else if (pilihan == 7) {
            printBanner("PUTUS RELASI PRODUK - KATEGORI");
            string idProd, idKat;
            cout << " ID Produk   : ";
            cin >> idProd;
            cout << " ID Kategori : ";
            cin >> idKat;

            adrProduk P = findProduk(LP, idProd);
            adrKategori K = findKategori(LK, idKat);
            if (P != NULL && K != NULL) {
                adrRelasi R = findRelasi(LR, P, K);
                if (R != NULL) {
                    if (countKategoriOfProduk(LR, P) <= 1) {
                        printStatus("DITOLAK", "Produk wajib memiliki minimal 1 kategori!");
                    } else {
                        deleteRelasi(LR, R);
                        printStatus("OK", "Relasi berhasil diputus.");
                    }
                } else {
                    printStatus("GAGAL", "Relasi tidak ditemukan.");
                }
            } else {
                printStatus("GAGAL", "Produk atau Kategori tidak ditemukan.");
            }

        } else if (pilihan == 8) {
            printBanner("HAPUS PRODUK");
            string idProd;
            cout << " ID Produk yang akan dihapus: ";
            cin >> idProd;
            if (findProduk(LP, idProd) != NULL) {
                deleteProduk(LP, LR, idProd);
                printStatus("OK", "Produk beserta seluruh relasinya telah dihapus.");
            } else {
                printStatus("GAGAL", "ID Produk tidak ditemukan.");
            }

        } else if (pilihan == 9) {
            printBanner("HAPUS KATEGORI");
            string idKat;
            cout << " ID Kategori yang akan dihapus: ";
            cin >> idKat;
            if (findKategori(LK, idKat) != NULL) {
                deleteKategori(LK, LR, idKat);
                deleteNodeBST(rootKategori, idKat);
                printStatus("OK", "Kategori dihapus dari MLL dan BST.");
            } else {
                printStatus("GAGAL", "ID Kategori tidak ditemukan.");
            }

        } else if (pilihan == 10) {
            printBanner("PENCARIAN CEPAT KATEGORI (BST)");
            string idKat;
            cout << " Masukkan ID Kategori: ";
            cin >> idKat;

            adrBST hasil = searchBST(rootKategori, idKat);
            if (hasil != NULL) {
                adrKategori katMLL = findKategori(LK, idKat);
                int jmlProd = 0;
                if (katMLL != NULL) {
                    jmlProd = countProdukOfKategori(LR, katMLL);
                }
                cout << "\n +-------------------------------------------+" << endl;
                cout << " | DITEMUKAN DI BST                          |" << endl;
                cout << " | ID Kategori   : " << padRight(hasil->info.idKategori, 25) << " |" << endl;
                cout << " | Nama Kategori : " << padRight(hasil->info.namaKategori, 25) << " |" << endl;
                cout << " | Total Produk  : " << padRight(to_string(jmlProd) + " item", 25) << " |" << endl;
                cout << " +-------------------------------------------+" << endl;
            } else {
                printStatus("TIDAK ADA", "Kategori '" + idKat + "' tidak ditemukan di pohon BST.");
            }

        } else if (pilihan == 11) {
            printBanner("TRAVERSAL POHON BST KATEGORI");
            if (rootKategori == NULL) {
                printStatus("INFO", "Pohon BST masih kosong.");
            } else {
                cout << "\n [1] IN-ORDER (Terurut ID):" << endl;
                inOrder(rootKategori);
                cout << "\n [2] PRE-ORDER (Root -> Left -> Right):" << endl;
                preOrder(rootKategori);
                cout << "\n [3] POST-ORDER (Left -> Right -> Root):" << endl;
                postOrder(rootKategori);
            }

        } else if (pilihan == 12) {
            printBanner("VISUALISASI STRUKTUR & STATISTIK BST");
            if (rootKategori == NULL) {
                printStatus("INFO", "Pohon BST masih kosong.");
            } else {
                cout << " Struktur Pohon (Root di paling atas):" << endl;
                cout << " (ROOT) [" << rootKategori->info.idKategori << "] " << rootKategori->info.namaKategori << endl;
                printVisualBST(rootKategori->left, " ", true);
                printVisualBST(rootKategori->right, " ", false);

                cout << "\n +------------------------------------------------------+" << endl;
                cout << " | Key Terkecil (Min) : " << padRight(getMinKey(rootKategori), 31) << " |" << endl;
                cout << " | Key Terbesar (Max) : " << padRight(getMaxKey(rootKategori), 31) << " |" << endl;
                cout << " | Tinggi Pohon       : " << padRight(to_string(getHeight(rootKategori)), 31) << " |" << endl;
                cout << " | Total Node         : " << padRight(to_string(countNodes(rootKategori)) + " kategori", 31) << " |" << endl;
                cout << " +------------------------------------------------------+" << endl;
            }

        } else if (pilihan == 13) {
            printBanner("ANALITIK PENJUALAN & KATEGORI TERLARIS");
            analitikPenjualan(LK, LR);
        } else if (pilihan == 0) {
            printStatus("BYE", "Terima kasih! Program ditutup.");
        } else {
            printStatus("!", "Pilihan menu tidak valid. Masukkan angka 0 - 13.");
        }
    }

    return 0;
}
