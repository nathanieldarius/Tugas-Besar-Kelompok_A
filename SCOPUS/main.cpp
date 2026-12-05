#include "interface.h"
#include "dummy.h"

int main()
{
    ListPaper LPa;
    ListPenulis LP;
    BST T;

    CreateList(LPa);
    CreateList(LP);
    CreateBST(T);

    dummyPenulis(LP);
    dummyPaper(LPa);
    dummyKepengarangan(LPa, LP);
    dummyPengajuan(T);

    menu(LPa, LP, T);
    return 0;
}