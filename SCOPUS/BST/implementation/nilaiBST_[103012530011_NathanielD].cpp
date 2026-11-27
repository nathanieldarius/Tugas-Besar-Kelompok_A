#include "../../BST/header/nilaiBST.h"

namespace
{
    int bandingkan(const Pengajuan &a, const Pengajuan &b)
    /* <0 jika a sebelum b, 0 jika sama, >0 jika a sesudah b */
    {
        if (a.biaya != b.biaya) return a.biaya < b.biaya ? -1 : 1;
        if (a.idPaper != b.idPaper) return a.idPaper < b.idPaper ? -1 : 1;
        if (a.idPenulis != b.idPenulis) return a.idPenulis < b.idPenulis ? -1 : 1;
        if (a.namaJurnal != b.namaJurnal) return a.namaJurnal < b.namaJurnal ? -1 : 1;
        return 0;
    }

    addressN cari(addressN P, const string &idPaper, const string &idPenulis, const string &jurnal)
    /* traversal, karena urutan BST berdasarkan biaya, bukan identitas */
    {
        if (P == NULL) return NULL;
        if (P->info.idPaper == idPaper && P->info.idPenulis == idPenulis &&
            P->info.namaJurnal == jurnal) return P;
        addressN L = cari(P->left, idPaper, idPenulis, jurnal);
        if (L != NULL) return L;
        return cari(P->right, idPaper, idPenulis, jurnal);
    }
}

bool sebelum(const Pengajuan &left, const Pengajuan &right)
{
    return bandingkan(left, right) < 0;
}

bool isEmpty(BST T)
{
    return T.root == NULL;
}

void CreateBST(BST &T)
{
    T.root = NULL;
}

addressN createElemen(infotypeN x)
{
    addressN P = new nodePengajuan;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void dealokasi(addressN &P)
{
    delete P;
    P = NULL;
}

addressN findNode(BST T, string idPaper, string idPenulis, string namaJurnal)
{
    return cari(T.root, idPaper, idPenulis, namaJurnal);
}

void insertNode(BST &T, addressN P)
{
    P->left = NULL;
    P->right = NULL;
    addressN *link = &T.root;
    while (*link != NULL) {
        link = sebelum(P->info, (*link)->info) ? &(*link)->left : &(*link)->right;
    }
    *link = P;
}

void deleteNode(BST &T, addressN &P)
{
    if (P == NULL) return;
    addressN *link = &T.root;
    while (*link != NULL && *link != P) {
        link = sebelum(P->info, (*link)->info) ? &(*link)->left : &(*link)->right;
    }
    if (*link == NULL) { P = NULL; return; }   // P tidak ada di T

    if (P->left == NULL) {
        *link = P->right;
    } else if (P->right == NULL) {
        *link = P->left;
    } else {
        addressN *sl = &P->right;               // successor = minimum subtree kanan
        while ((*sl)->left != NULL) sl = &(*sl)->left;
        addressN S = *sl;
        *sl = S->right;
        S->left = P->left;
        S->right = P->right;
        *link = S;
    }
    P->left = NULL;
    P->right = NULL;
}

void deletePengajuan(BST &T, string idPaper, string idPenulis, string namaJurnal)
{
    addressN P = findNode(T, idPaper, idPenulis, namaJurnal);
    if (P != NULL) {
        deleteNode(T, P);
        dealokasi(P);
    }
}