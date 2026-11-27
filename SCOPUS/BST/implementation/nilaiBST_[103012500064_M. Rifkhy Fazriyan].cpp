#include "../../BST/header/nilaiBST.h"

#include "../../BST/header/nilaiBST.h"

namespace
{
    void cetak(addressN P)
    {
        cout << P->info.idPaper << " | " << P->info.idPenulis << " | "
             << P->info.namaJurnal << " | Biaya " << P->info.biaya
             << " | " << P->info.status << endl;
    }

    void inOrder(addressN P)   { if (P) { inOrder(P->left); cetak(P); inOrder(P->right); } }
    void preOrder(addressN P)  { if (P) { cetak(P); preOrder(P->left); preOrder(P->right); } }
    void postOrder(addressN P) { if (P) { postOrder(P->left); postOrder(P->right); cetak(P); } }

    int tinggi(addressN P)
    {
        if (P == NULL) return 0;
        int l = tinggi(P->left), r = tinggi(P->right);
        return 1 + (l > r ? l : r);
    }

    int hitung(addressN P)
    {
        return P == NULL ? 0 : 1 + hitung(P->left) + hitung(P->right);
    }
}

void printInOrder(BST T)   { if (isEmpty(T)) cout << "BST kosong." << endl; else inOrder(T.root); }
void printPreOrder(BST T)  { if (isEmpty(T)) cout << "BST kosong." << endl; else preOrder(T.root); }
void printPostOrder(BST T) { if (isEmpty(T)) cout << "BST kosong." << endl; else postOrder(T.root); }

addressN findMin(BST T)
{
    addressN P = T.root;
    while (P != NULL && P->left != NULL) P = P->left;
    return P;
}

addressN findMax(BST T)
{
    addressN P = T.root;
    while (P != NULL && P->right != NULL) P = P->right;
    return P;
}

int tinggiBST(BST T)  { return tinggi(T.root); }
int jumlahNode(BST T) { return hitung(T.root); }

infotypeN inputPengajuan()
{
    infotypeN x;
    cout << "ID paper                  : "; cin >> x.idPaper;
    cout << "ID penulis pengaju        : "; cin >> x.idPenulis;
    cin.ignore();
    cout << "Nama jurnal/konferensi    : "; getline(cin, x.namaJurnal);
    cout << "Biaya pengajuan           : "; cin >> x.biaya;
    cin.ignore();
    cout << "Status (submitted/under review/accepted/rejected) : "; getline(cin, x.status);
    return x;
}