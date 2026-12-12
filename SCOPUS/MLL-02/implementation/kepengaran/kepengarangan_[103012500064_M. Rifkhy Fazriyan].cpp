#include "../../header/kepengarangan.h"

bool isEmpty(ListKepengarangan LK)
{
    return LK.first == NULL;
}

void CreateList(ListKepengarangan &LK)
{
    LK.first = NULL;
    LK.last = NULL;
}

addressK createElemen(infotypeK x, addressP pPenulis)
{
    addressK P = new elmKepengarangan;
    P->info = x;
    P->next = NULL;
    P->pPenulis = pPenulis;
    return P;
}

void dealokasi(addressK &P)
{
    delete P;   // elemen mata kuliah tidak ikut dihapus
    P = NULL;
}

addressK findElm(ListKepengarangan LK, string idPenulis)
{
    addressK P = LK.first;
    while (P != NULL && (P->pPenulis == NULL || P->pPenulis->info.idPenulis != idPenulis)) {
        P = P->next;
    }
    return P;
}

void insertFirst(ListKepengarangan &LK, addressK P)
{
    P->next = LK.first;
    LK.first = P;
    if (LK.last == NULL) {
        LK.last = P;
    }
}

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