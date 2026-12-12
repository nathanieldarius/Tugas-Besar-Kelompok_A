#ifndef NILAIBST_H_INCLUDED
#define NILAIBST_H_INCLUDED
#include <string>
#include <iostream>

using namespace std;

struct Pengajuan
{
    string idPaper;
    string idPenulis;     // penulis pengaju
    string namaJurnal;    // nama jurnal/konferensi
    int biaya;            // key BST
    string status;        // submitted / under review / accepted / rejected
};

typedef Pengajuan infotypeN;              // variabel alias untuk infor
typedef struct nodePengajuan *addressN;   // variabel alias untuk pointer

// kerangka dari elemen node
struct nodePengajuan
{
    infotypeN info;
    addressN left;
    addressN right;
};

// kerangka dari BST
struct BST
{
    addressN root;
};

bool sebelum(const Pengajuan &left, const Pengajuan &right);
/*  record left dan right terdefinisi,
    true jika left berada sebelum right: biaya lebih kecil,
        lalu idPaper, idPenulis, namaJurnal sebagai tie-breaker */

// pengecekan apakah BST kosong
bool isEmpty(BST T);
/*  BST T terdefinisi,
    true jika BST kosong dan false jika tidak kosong */

// pembuatan BST kosong
void CreateBST(BST &T);
/* terbentuk BST kosong */

// manajemen memori
addressN createElemen(infotypeN x);
/* info x terdefinisi,
    mengembalikan alamat node berisi x dengan anak kiri dan kanan NULL */

void dealokasi(addressN &P);
/*  pointer P terdefinisi,
    memori yang digunakan P dikembalikan ke sistem */

// pencarian sebuah elemen node
addressN findNode(BST T, string idPaper, string idPenulis, string namaJurnal);
/*  BST T dan identitas pengajuan terdefinisi,
   mengembalikan alamat node yang cocok atau NULL jika tidak ditemukan */

// penambahan elemen
void insertNode(BST &T, addressN P);
/*  terdefinisi BST T yang mungkin kosong dan elemen node P,
    menempatkan P berdasarkan biaya pengajuan (kecil di kiri, besar di kanan) */

// penghapusan node yang sudah diketahui alamatnya
void deleteNode(BST &T, addressN &P);
/*  terdefinisi BST T yang mungkin kosong dan node P,
   P dilepas dari BST (belum di-dealokasi); node lain menggantikan
        posisi P sesuai aturan BST */

void deletePengajuan(BST &T, string idPaper, string idPenulis, string namaJurnal);
/*  terdefinisi BST T dan identitas pengajuan,
    record yang cocok dihapus jika ditemukan */

void printInOrder(BST T);
/*  terdefinisi BST T,
    seluruh record ditampilkan dengan traversal in-order (biaya naik) */

void printPreOrder(BST T);
/*  terdefinisi BST T,
    seluruh record ditampilkan dengan traversal pre-order */

void printPostOrder(BST T);
/*  terdefinisi BST T,
    seluruh record ditampilkan dengan traversal post-order */

addressN findMin(BST T);
/*  terdefinisi BST T,
    mengembalikan node dengan biaya minimum atau NULL jika BST kosong */

addressN findMax(BST T);
/*  terdefinisi BST T,
    mengembalikan node dengan biaya maksimum atau NULL jika BST kosong */

int tinggiBST(BST T);
/*  terdefinisi BST T,
   mengembalikan tinggi BST; tinggi pohon kosong adalah 0 */

int jumlahNode(BST T);
/* terdefinisi BST T,
    mengembalikan jumlah node dalam BST */

infotypeN inputPengajuan();
/*  meminta data pengajuan dari user */

#endif // NILAIBST_H_INCLUDED