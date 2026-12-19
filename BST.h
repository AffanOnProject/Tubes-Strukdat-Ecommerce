#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include <string>
#include "produk_kategori.h"

using namespace std;

typedef struct NodeBST *adrBST;

struct NodeBST {
    Kategori info;
    adrBST left;
    adrBST right;
};

void createTree(adrBST &root);
adrBST alokasiBST(Kategori x);

void insertBST(adrBST &root, adrBST P);
adrBST searchBST(adrBST root, string idKategori);

adrBST findMinNode(adrBST root);
void deleteNodeBST(adrBST &root, string idKategori);

void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);

string getMinKey(adrBST root);
string getMaxKey(adrBST root);
int getHeight(adrBST root);
int countNodes(adrBST root);

#endif // BST_H_INCLUDED
