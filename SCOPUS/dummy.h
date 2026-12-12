#ifndef DUMMY_H_INCLUDED
#define DUMMY_H_INCLUDED
#include "MLL-02/header/penulis.h"
#include "MLL-02/header/kepengarangan.h"
#include "MLL-02/header/paper.h"
#include "BST/header/nilaiBST.h"

void dummyPenulis(ListPenulis &LP);
/*  LP terdefinisi dan kosong, LP berisi minimal 5 data penulis */

void dummyPaper(ListPaper &LPa);
/*  LPa terdefinisi dan kosong, LPa berisi minimal 5 data paper */

void dummyKepengarangan(ListPaper &LPa, ListPenulis &LP);
/*  LPa berisi 5 paper dan LP berisi 5 penulis,
 daftar kepengarangan pada elemen paper berisi minimal 10 relasi ke penulis */

void dummyPengajuan(BST &T);
/*  T terdefinisi dan kosong, T berisi minimal 10 data pengajuan paper */

#endif // DUMMY_H_INCLUDED