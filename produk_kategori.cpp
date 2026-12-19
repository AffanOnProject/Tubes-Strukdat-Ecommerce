#include "produk_kategori.h"

using namespace std;

void createListProduk(ListProduk &LP) {
    LP.first = NULL;
    LP.last = NULL;
}

void createListKategori(ListKategori &LK) {
    LK.first = NULL;
    LK.last = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
    LR.last = NULL;
}

adrProduk alokasiProduk(Produk x) {
    adrProduk P = new elmProduk;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

adrKategori alokasiKategori(Kategori x) {
    adrKategori K = new elmKategori;
    K->info = x;
    K->next = NULL;
    K->prev = NULL;
    return K;
}

adrRelasi alokasiRelasi(adrProduk P, adrKategori K) {
    adrRelasi R = new elmRelasi;
    R->parent = P;
    R->child = K;
    R->next = NULL;
    R->prev = NULL;
    return R;
}

void insertFirstProduk(ListProduk &LP, adrProduk P) {
    if (LP.first == NULL) {
        LP.first = P;
        LP.last = P;
    } else {
        P->next = LP.first;
        LP.first->prev = P;
        LP.first = P;
    }
}

void insertLastKategori(ListKategori &LK, adrKategori K) {
    if (LK.first == NULL) {
        LK.first = K;
        LK.last = K;
    } else {
        K->prev = LK.last;
        LK.last->next = K;
        LK.last = K;
    }
}

void insertLastRelasi(ListRelasi &LR, adrRelasi R) {
    if (LR.first == NULL) {
        LR.first = R;
        LR.last = R;
    } else {
        R->prev = LR.last;
        LR.last->next = R;
        LR.last = R;
    }
}

adrProduk findProduk(ListProduk LP, string idProduk) {
    adrProduk P = LP.first;
    adrProduk found = NULL;
    while (P != NULL && found == NULL) {
        if (P->info.idProduk == idProduk) {
            found = P;
        }
        P = P->next;
    }
    return found;
}

adrKategori findKategori(ListKategori LK, string idKategori) {
    adrKategori K = LK.first;
    adrKategori found = NULL;
    while (K != NULL && found == NULL) {
        if (K->info.idKategori == idKategori) {
            found = K;
        }
        K = K->next;
    }
    return found;
}

adrRelasi findRelasi(ListRelasi LR, adrProduk P, adrKategori K) {
    adrRelasi R = LR.first;
    adrRelasi found = NULL;
    while (R != NULL && found == NULL) {
        if (R->parent == P && R->child == K) {
            found = R;
        }
        R = R->next;
    }
    return found;
}

void deleteRelasi(ListRelasi &LR, adrRelasi &R) {
    if (R != NULL) {
        if (R == LR.first && R == LR.last) {
            LR.first = NULL;
            LR.last = NULL;
        } else if (R == LR.first) {
            LR.first = R->next;
            LR.first->prev = NULL;
        } else if (R == LR.last) {
            LR.last = R->prev;
            LR.last->next = NULL;
        } else {
            R->prev->next = R->next;
            R->next->prev = R->prev;
        }
        delete R;
        R = NULL;
    }
}

void deleteProduk(ListProduk &LP, ListRelasi &LR, string idProduk) {
    adrProduk P = findProduk(LP, idProduk);
    if (P != NULL) {
        adrRelasi R = LR.first;
        while (R != NULL) {
            adrRelasi nextR = R->next;
            if (R->parent == P) {
                deleteRelasi(LR, R);
            }
            R = nextR;
        }

        if (P == LP.first && P == LP.last) {
            LP.first = NULL;
            LP.last = NULL;
        } else if (P == LP.first) {
            LP.first = P->next;
            LP.first->prev = NULL;
        } else if (P == LP.last) {
            LP.last = P->prev;
            LP.last->next = NULL;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }
        delete P;
    }
}

void deleteKategori(ListKategori &LK, ListRelasi &LR, string idKategori) {
    adrKategori K = findKategori(LK, idKategori);
    if (K != NULL) {
        adrRelasi R = LR.first;
        while (R != NULL) {
            adrRelasi nextR = R->next;
            if (R->child == K) {
                deleteRelasi(LR, R);
            }
            R = nextR;
        }

        if (K == LK.first && K == LK.last) {
            LK.first = NULL;
            LK.last = NULL;
        } else if (K == LK.first) {
            LK.first = K->next;
            LK.first->prev = NULL;
        } else if (K == LK.last) {
            LK.last = K->prev;
            LK.last->next = NULL;
        } else {
            K->prev->next = K->next;
            K->next->prev = K->prev;
        }
        delete K;
    }
}

void showAllProdukWithKategori(ListProduk LP, ListRelasi LR) {
    adrProduk P = LP.first;
    if (P == NULL) {
        cout << "Belum ada data produk." << endl;
    }
    while (P != NULL) {
        cout << "[" << P->info.idProduk << "] " << P->info.namaProduk
             << " | Harga: Rp" << P->info.harga
             << " | Terjual: " << P->info.unitTerjual << endl;
        cout << "   Kategori: ";

        adrRelasi R = LR.first;
        bool ada = false;
        while (R != NULL) {
            if (R->parent == P) {
                if (ada) {
                    cout << ", ";
                }
                cout << R->child->info.namaKategori << " (" << R->child->info.idKategori << ")";
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "-";
        }
        cout << endl;
        P = P->next;
    }
}

void showAllKategoriWithProduk(ListKategori LK, ListRelasi LR) {
    adrKategori K = LK.first;
    if (K == NULL) {
        cout << "Belum ada data kategori." << endl;
    }
    while (K != NULL) {
        cout << "[" << K->info.idKategori << "] " << K->info.namaKategori << endl;
        cout << "   Daftar Produk: ";

        adrRelasi R = LR.first;
        bool ada = false;
        while (R != NULL) {
            if (R->child == K) {
                if (ada) {
                    cout << ", ";
                }
                cout << R->parent->info.namaProduk << " (" << R->parent->info.idProduk << ")";
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "(Belum ada produk)";
        }
        cout << endl;
        K = K->next;
    }
}

int countKategoriOfProduk(ListRelasi LR, adrProduk P) {
    int count = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P) {
            count++;
        }
        R = R->next;
    }
    return count;
}

int countProdukOfKategori(ListRelasi LR, adrKategori K) {
    int count = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == K) {
            count++;
        }
        R = R->next;
    }
    return count;
}

void analitikPenjualan(ListKategori LK, ListRelasi LR) {
    adrKategori K = LK.first;
    if (K == NULL) {
        cout << "Belum ada data kategori untuk dianalisis." << endl;
    } else {
        adrKategori katTerlaris = NULL;
        int maxUnit = -1;
        long long totalPendapatanTerlaris = 0;

        cout << "+-------------+----------------------+------------+----------------------+" << endl;
        cout << "| ID Kategori | Nama Kategori        | Total Unit | Total Pendapatan     |" << endl;
        cout << "+-------------+----------------------+------------+----------------------+" << endl;

        while (K != NULL) {
            int totalUnit = 0;
            long long totalPendapatan = 0;

            adrRelasi R = LR.first;
            while (R != NULL) {
                if (R->child == K) {
                    totalUnit += R->parent->info.unitTerjual;
                    totalPendapatan += (long long)R->parent->info.harga * (long long)R->parent->info.unitTerjual;
                }
                R = R->next;
            }

            if (totalUnit > maxUnit) {
                maxUnit = totalUnit;
                katTerlaris = K;
                totalPendapatanTerlaris = totalPendapatan;
            }

            cout << "| " << K->info.idKategori;
            int spasiId = 11 - (int)K->info.idKategori.length();
            while (spasiId > 0) {
                cout << " ";
                spasiId--;
            }

            cout << " | " << K->info.namaKategori;
            int spasiNama = 20 - (int)K->info.namaKategori.length();
            while (spasiNama > 0) {
                cout << " ";
                spasiNama--;
            }

            string strUnit = to_string(totalUnit);
            cout << " | " << strUnit;
            int spasiUnit = 10 - (int)strUnit.length();
            while (spasiUnit > 0) {
                cout << " ";
                spasiUnit--;
            }

            string strRp = "Rp" + to_string(totalPendapatan);
            cout << " | " << strRp;
            int spasiRp = 20 - (int)strRp.length();
            while (spasiRp > 0) {
                cout << " ";
                spasiRp--;
            }
            cout << " |" << endl;

            K = K->next;
        }
        cout << "+-------------+----------------------+------------+----------------------+" << endl;

        if (katTerlaris != NULL) {
            cout << "\n[KATEGORI TERLARIS] " << katTerlaris->info.namaKategori
                 << " (" << katTerlaris->info.idKategori << ") dengan "
                 << maxUnit << " unit terjual (Pendapatan: Rp" << totalPendapatanTerlaris << ")." << endl;
        }
    }
}
