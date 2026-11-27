#include "../../header/paper.h"

void insertLast(ListPaper &LPa, addressPaper P)
{
    if (isEmpty(LPa)) {
        insertFirst(LPa, P);
    } else {
        P->next = NULL;
        P->prev = LPa.last;
        LPa.last->next = P;
        LPa.last = P;
    }
}

void deleteFirst(ListPaper &LPa, addressPaper &P)
{
    P = LPa.first;
    if (P != NULL) {
        if (LPa.first == LPa.last) {
            LPa.first = NULL;
            LPa.last = NULL;
        } else {
            LPa.first = P->next;
            LPa.first->prev = NULL;
        }
        P->next = NULL;
        P->prev = NULL;
    }
}

void deleteLast(ListPaper &LPa, addressPaper &P)
{
    P = LPa.last;
    if (P != NULL) {
        if (LPa.first == LPa.last) {
            LPa.first = NULL;
            LPa.last = NULL;
        } else {
            LPa.last = P->prev;
            LPa.last->next = NULL;
        }
        P->next = NULL;
        P->prev = NULL;
    }
}

void deleteAfter(ListPaper &LPa, addressPaper Prec, addressPaper &P)
{
    if (Prec == NULL || Prec->next == NULL) {
        P = NULL;
    } else if (Prec->next == LPa.last) {
        deleteLast(LPa, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = NULL;
        P->prev = NULL;
    }
}

void printInfo(ListPaper LPa)
{
    addressPaper P = LPa.first;
    if (P == NULL) {
        cout << "Daftar paper kosong." << endl;
    }
    while (P != NULL) {
        cout << P->info.idPaper << " | " << P->info.judul << " | "
             << P->info.bidang << " | " << P->info.tahun << endl;
        printInfo(P->LK);
        P = P->next;
    }
}

bool isPenulisUsed(ListPaper LPa, addressP pPenulis)
{
    addressPaper P = LPa.first;
    while (P != NULL) {
        addressK Q = P->LK.first;
        while (Q != NULL) {
            if (Q->pPenulis == pPenulis) {
                return true;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    return false;
}

infotypePaper inputPaper()
{
    infotypePaper x;
    cout << "ID paper : "; cin >> x.idPaper;
    cin.ignore();
    cout << "Judul    : "; getline(cin, x.judul);
    cout << "Bidang   : "; getline(cin, x.bidang);
    cout << "Tahun    : "; cin >> x.tahun;
    return x;
}
