#include "../../header/paper.h"

bool isEmpty(ListPaper LPa)
{
    return LPa.first == NULL;
}

void CreateList(ListPaper &LPa)
{
    LPa.first = NULL;
    LPa.last = NULL;
}

addressPaper createElemen(infotypePaper x)
{
    addressPaper P = new elmPaper;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    CreateList(P->LK);
    return P;
}

void dealokasi(addressPaper &P)
{
    addressK Q;
    while (!isEmpty(P->LK)) {
        deleteFirst(P->LK, Q);
        dealokasi(Q);
    }
    delete P;
    P = NULL;
}

addressPaper findElm(ListPaper LPa, string idPaper)
{
    addressPaper P = LPa.first;
    while (P != NULL && P->info.idPaper != idPaper) {
        P = P->next;
    }
    return P;
}

void insertFirst(ListPaper &LPa, addressPaper P)
{
    P->prev = NULL;
    P->next = LPa.first;
    if (LPa.first != NULL) {
        LPa.first->prev = P;
    } else {
        LPa.last = P;
    }
    LPa.first = P;
}

void insertAfter(ListPaper &LPa, addressPaper Prec, addressPaper P)
{
    if (Prec == NULL) {
        insertFirst(LPa, P);
    } else if (Prec == LPa.last) {
        insertLast(LPa, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

