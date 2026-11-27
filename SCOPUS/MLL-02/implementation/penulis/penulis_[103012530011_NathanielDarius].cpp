#include "../../header/penulis.h"

void insertLast(ListPenulis &LP, addressP P)
{
    if (isEmpty(LP)) {
        insertFirst(LP, P);
    } else {
        addressP Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = NULL;
    }
}

void deleteFirst(ListPenulis &LP, addressP &P)
{
    P = LP.first;
    if (P != NULL) {
        LP.first = P->next;
        P->next = NULL;
    }
}

void deleteLast(ListPenulis &LP, addressP &P)
{
    if (isEmpty(LP)) {
        P = NULL;
    } else if (LP.first->next == NULL) {
        deleteFirst(LP, P);
    } else {
        addressP Q = LP.first;
        while (Q->next->next != NULL) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = NULL;
    }
}

void deleteAfter(ListPenulis &LP, addressP Prec, addressP &P)
{
    if (Prec == NULL || Prec->next == NULL) {
        P = NULL;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = NULL;
    }
}

void printInfo(ListPenulis LP)
{
    addressP P = LP.first;
    if (P == NULL) {
        cout << "Daftar penulis kosong." << endl;
    }
    while (P != NULL) {
        cout << P->info.idPenulis << " | " << P->info.nama << " | "
             << P->info.institusi << " | " << P->info.email << endl;
        P = P->next;
    }
}

infotypeP inputPenulis()
{
    infotypeP x;
    cout << "ID penulis : "; cin >> x.idPenulis;
    cin.ignore();
    cout << "Nama       : "; getline(cin, x.nama);
    cout << "Institusi  : "; getline(cin, x.institusi);
    cout << "Email      : "; cin >> x.email;
    return x;
}
