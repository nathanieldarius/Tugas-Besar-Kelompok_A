#ifndef BONUS_H_INCLUDED
#define BONUS_H_INCLUDED
#include "../../MLL-02/header/penulis.h"
#include "../../MLL-02/header/kepengarangan.h"
#include "../../MLL-02/header/paper.h"
#include "../../BST/header/nilaiBST.h"

void bonus1(ListPaper &LPa, ListPenulis &LP, BST &T);
/*  Menampilkan informasi penulis dengan karya ilmiah terbanyak,
yang berstatus terpublish (accepted).*/

void bonus2(ListPaper &LPa, ListPenulis &LP, BST &T);
/*  Menampilkan paper yang belum mendapatkan keputusan review,
 (status submitted atau under review).*/

void bonus3(ListPaper &LPa, ListPenulis &LP, BST &T);
/*  Menampilkan riwayat transaksi pengajuan berdasarkan nama penulis.*/

/* fungsi bantu (didefinisikan di khusus.cpp) */

void cetakRupiah(long long n);
/* n terdefinisi,
 n ditampilkan dengan format Rp 1.500.000 */

string hurufKecil(string s);
/*  s terdefinisi,
    mengembalikan s dengan semua huruf kapital diubah menjadi huruf kecil */

bool mengandung(string teks, string kata);
/*  teks dan kata terdefinisi,
    true jika kata ada di dalam teks, tanpa membedakan huruf besar/kecil */

string judulPaper(ListPaper &LPa, string idPaper);
/* list paper dan id paper terdefinisi,
  mengembalikan judul paper, atau "-" jika tidak ditemukan */

string namaPenulis(ListPenulis &LP, string idPenulis);
/* list penulis dan id penulis terdefinisi,
    mengembalikan nama penulis, atau "-" jika tidak ditemukan */

#endif // BONUS_H_INCLUDED
