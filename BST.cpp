#include "bst.h"

void createTree(adrBST &root) {
    root = NULL;
}

adrBST alokasiBST(Kategori x) {
    adrBST P = new NodeBST;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void insertBST(adrBST &root, adrBST P) {
    if (root == NULL) {
        root = P;
    } else if (P->info.idKategori < root->info.idKategori) {
        insertBST(root->left, P);
    } else if (P->info.idKategori > root->info.idKategori) {
        insertBST(root->right, P);
    }
}

adrBST searchBST(adrBST root, string idKategori) {
    adrBST curr = root;
    adrBST found = NULL;
    while (curr != NULL && found == NULL) {
        if (idKategori == curr->info.idKategori) {
            found = curr;
        } else if (idKategori < curr->info.idKategori) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return found;
}

adrBST findMinNode(adrBST root) {
    adrBST curr = root;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

void deleteNodeBST(adrBST &root, string idKategori) {
    if (root != NULL) {
        if (idKategori < root->info.idKategori) {
            deleteNodeBST(root->left, idKategori);
        } else if (idKategori > root->info.idKategori) {
            deleteNodeBST(root->right, idKategori);
        } else {
            if (root->left == NULL && root->right == NULL) {
                delete root;
                root = NULL;
            } else if (root->left == NULL) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == NULL) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                adrBST temp = findMinNode(root->right);
                root->info = temp->info;
                deleteNodeBST(root->right, temp->info.idKategori);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != NULL) {
        inOrder(root->left);
        cout << "[" << root->info.idKategori << "] " << root->info.namaKategori << endl;
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != NULL) {
        cout << "[" << root->info.idKategori << "] " << root->info.namaKategori << endl;
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "[" << root->info.idKategori << "] " << root->info.namaKategori << endl;
    }
}

string getMinKey(adrBST root) {
    string hasil = "(Pohon Kosong)";
    if (root != NULL) {
        adrBST curr = root;
        while (curr->left != NULL) {
            curr = curr->left;
        }
        hasil = curr->info.idKategori + " (" + curr->info.namaKategori + ")";
    }
    return hasil;
}

string getMaxKey(adrBST root) {
    string hasil = "(Pohon Kosong)";
    if (root != NULL) {
        adrBST curr = root;
        while (curr->right != NULL) {
            curr = curr->right;
        }
        hasil = curr->info.idKategori + " (" + curr->info.namaKategori + ")";
    }
    return hasil;
}

int getHeight(adrBST root) {
    int tinggi = 0;
    if (root == NULL) {
        tinggi = -1;
    } else {
        int kiri = getHeight(root->left);
        int kanan = getHeight(root->right);
        if (kiri > kanan) {
            tinggi = 1 + kiri;
        } else {
            tinggi = 1 + kanan;
        }
    }
    return tinggi;
}

int countNodes(adrBST root) {
    int jumlah = 0;
    if (root != NULL) {
        jumlah = 1 + countNodes(root->left) + countNodes(root->right);
    }
    return jumlah;
}
