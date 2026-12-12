#ifndef PAPER_H_INCLUDED
#define PAPER_H_INCLUDED
#include "penulis.h"
#include "kepengarangan.h"
#include <string>
#include <iostream>

using namespace std;

struct Paper
{
    string idPaper;
    string judul;
    string bidang;
    int tahun;
};

typedef Paper infotypePaper;              // variabel alias untuk infor
typedef struct elmPaper *addressPaper;    // variabel alias untuk pointer

// kerangka dari elemen list
struct elmPaper
{
    infotypePaper info;
    addressPaper next;
    addressPaper prev;
    ListKepengarangan LK;   // daftar relasi kepengarangan milik paper
};

// kerangka dari list
struct ListPaper
{
    addressPaper first;
    addressPaper last;
};

// pengecekan apakah list kosong
bool isEmpty(ListPaper LPa);
/*  list LPa terdefinisi,
    true jika list kosong dan false jika tidak kosong */

void CreateList(ListPaper &LPa);
/*  terbentuk list kosong */

// manajemen memori
addressPaper createElemen(infotypePaper x);
/*  info paper x terdefinisi
    mengembalikan alamat elemen berisi x dengan prev/next NULL
        dan daftar kepengarangan dalam keadaan kosong */

void dealokasi(addressPaper &P);
/* pointer P terdefinisi,
    elemen paper dan seluruh elemen kepengarangannya di-dealokasi;
        elemen penulis yang dirujuk tidak ikut dihapus */

// pencarian sebuah elemen list
addressPaper findElm(ListPaper LPa, string idPaper);
/*  list LPa dan id paper terdefinisi,
    mengembalikan alamat elemen paper yang cocok atau NULL jika tidak ditemukan */

// penambahan elemen *
void insertFirst(ListPaper &LPa, addressPaper P);
/*  terdefinisi list LPa yang mungkin kosong dan elemen list P,
    menempatkan elemen beralamat P pada awal list */

void insertAfter(ListPaper &LPa, addressPaper Prec, addressPaper P);
/*  terdefinisi list LPa yang mungkin kosong, elemen list P dan elemen list Prec,
   menempatkan elemen beralamat P sesudah elemen beralamat Prec */

void insertLast(ListPaper &LPa, addressPaper P);
/*  terdefinisi list LPa yang mungkin kosong dan elemen list P,
   menempatkan elemen beralamat P pada akhir list */

// penghapusan sebuah elemen
void deleteFirst(ListPaper &LPa, addressPaper &P);
/*  terdefinisi list LPa yang mungkin kosong,
    P adalah alamat elemen pertama yang dihapus;
        elemen selanjutnya menjadi elemen pertama atau list kosong */

void deleteLast(ListPaper &LPa, addressPaper &P);
/*  terdefinisi list LPa yang mungkin kosong,
    P adalah alamat elemen terakhir yang dihapus;
        elemen sebelumnya menjadi elemen terakhir atau list kosong */

void deleteAfter(ListPaper &LPa, addressPaper Prec, addressPaper &P);
/*  terdefinisi list LPa yang mungkin kosong dan elemen list Prec,
    P adalah alamat elemen setelah Prec yang dihapus;
        elemen setelah P terhubung langsung dengan Prec */

void printInfo(ListPaper LPa);
/*  terdefinisi list LPa yang mungkin kosong,
  jika list tidak kosong menampilkan semua paper beserta penulisnya */

bool isPenulisUsed(ListPaper LPa, addressP pPenulis);
/*  terdefinisi list paper dan alamat penulis,
    true jika penulis masih direferensikan oleh kepengarangan suatu paper */

infotypePaper inputPaper();
/*  meminta data paper dari user */

#endif // PAPER_H_INCLUDED