#include "../../header/kepengarangan.h"

void insertAfter(ListKepengarangan &LK, addressK Prec, addressK P)
{
    if (Prec == NULL) {
        insertFirst(LK, P);
    } else {
        P->next = Prec->next;
        Prec->next = P;
        if (Prec == LK.last) {
            LK.last = P;
        }
    }
}

void insertLast(ListKepengarangan &LK, addressK P)
{
    if (isEmpty(LK)) {
        insertFirst(LK, P);
    } else {
        P->next = NULL;
        LK.last->next = P;
        LK.last = P;
    }
}

void deleteFirst(ListKepengarangan &LK, addressK &P)
{
    P = LK.first;
    if (P != NULL) {
        LK.first = P->next;
        if (LK.first == NULL) {
            LK.last = NULL;
        }
        P->next = NULL;
    }
}

void deleteLast(ListKepengarangan &LK, addressK &P)
{
    if (isEmpty(LK)) {
        P = NULL;
    } else if (LK.first == LK.last) {
        deleteFirst(LK, P);
    } else {
        addressK Q = LK.first;
        while (Q->next != LK.last) {
            Q = Q->next;
        }
        P = LK.last;
        Q->next = NULL;
        LK.last = Q;
    }
}

void deleteAfter(ListKepengarangan &LK, addressK Prec, addressK &P)
{
    if (Prec == NULL || Prec->next == NULL) {
        P = NULL;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P == LK.last) {
            LK.last = Prec;
        }
        P->next = NULL;
    }
}

void printInfo(ListKepengarangan LK)
{
    addressK P = LK.first;
    if (P == NULL) {
        cout << "   (belum ada penulis)" << endl;
    }
    while (P != NULL) {
        cout << "   " << P->info.urutan << ". " << P->info.peran;
        if (P->pPenulis != NULL) {
            cout << " | " << P->pPenulis->info.idPenulis << " " << P->pPenulis->info.nama;
        }
        cout << endl;
        P = P->next;
    }
}

infotypeK inputKepengarangan()
{
    infotypeK x;
    cout << "Urutan penulis : "; cin >> x.urutan;
    cin.ignore();
    cout << "Peran (penulis utama/anggota) : "; getline(cin, x.peran);
    return x;
}
