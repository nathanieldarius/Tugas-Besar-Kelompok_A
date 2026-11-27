#include "../../header/penulis.h"

bool isEmpty(ListPenulis LP)
{
    return LP.first == NULL;
}

void CreateList(ListPenulis &LP)
{
    LP.first = NULL;
}

addressP createElemen(infotypeP x)
{
    addressP P = new elmPenulis;
    P->info = x;
    P->next = NULL;
    return P;
}

void dealokasi(addressP &P)
{
    delete P;
    P = NULL;
}

addressP findElm(ListPenulis LP, string idPenulis)
{
    addressP P = LP.first;
    while (P != NULL && P->info.idPenulis != idPenulis) {
        P = P->next;
    }
    return P;
}

void insertFirst(ListPenulis &LP, addressP P)
{
    P->next = LP.first;
    LP.first = P;
}

void insertAfter(ListPenulis &LP, addressP Prec, addressP P)
{
    if (Prec == NULL) {
        insertFirst(LP, P);
    } else {
        P->next = Prec->next;
        Prec->next = P;
    }
}
