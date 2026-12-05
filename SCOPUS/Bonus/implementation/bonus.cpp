#include "../header/bonus.h"

bool adaAccepted(addressN P, string idPaper, string idPenulis)
/* F.S. true jika ada pengajuan accepted untuk paper tersebut oleh penulis tersebut */
{
    if (P == NULL) {
        return false;
    }
    if (P->info.idPaper == idPaper && P->info.idPenulis == idPenulis && P->info.status == "accepted") {
        return true;
    }
    return adaAccepted(P->left, idPaper, idPenulis) || adaAccepted(P->right, idPaper, idPenulis);
}

int hitungPaperAccepted(ListPaper &LPa, BST &T, string idPenulis)
/* F.S. mengembalikan jumlah paper berbeda milik penulis (sebagai pengaju) yang berstatus accepted */
{
    int jumlah = 0;
    addressPaper p = LPa.first;
    while (p != NULL) {
        if (adaAccepted(T.root, p->info.idPaper, idPenulis)) {
            jumlah++;
        }
        p = p->next;
    }
    return jumlah;
}

void tampilBelumDiputuskan(addressN P, ListPaper &LPa, ListPenulis &LP, int &jumlah)
/* F.S. menampilkan (in-order) pengajuan berstatus submitted atau under review */
{
    if (P != NULL) {
        tampilBelumDiputuskan(P->left, LPa, LP, jumlah);
        if (P->info.status == "submitted" || P->info.status == "under review") {
            addressPaper pa = findElm(LPa, P->info.idPaper);
            cout << P->info.idPaper << " | " << judulPaper(LPa, P->info.idPaper);
            if (pa != NULL) {
                cout << " | " << pa->info.bidang;
            }
            cout << endl;
            cout << "   Jurnal/konferensi: " << P->info.namaJurnal
                 << " | Pengaju: " << namaPenulis(LP, P->info.idPenulis)
                 << " | Status: " << P->info.status << endl;
            jumlah++;
        }
        tampilBelumDiputuskan(P->right, LPa, LP, jumlah);
    }
}

void tampilTransaksi(addressN P, string idPenulis, ListPaper &LPa, int &jumlah, long long &total)
/* F.S. menampilkan (in-order) pengajuan milik penulis; jumlah dan total biaya ikut bertambah */
{
    if (P != NULL) {
        tampilTransaksi(P->left, idPenulis, LPa, jumlah, total);
        if (P->info.idPenulis == idPenulis) {
            cout << "   " << P->info.idPaper << " | " << judulPaper(LPa, P->info.idPaper)
                 << " | " << P->info.namaJurnal << " | ";
            cetakRupiah(P->info.biaya);
            cout << " | " << P->info.status << endl;
            jumlah++;
            total = total + P->info.biaya;
        }
        tampilTransaksi(P->right, idPenulis, LPa, jumlah, total);
    }
}

void bonus1(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menampilkan informasi penulis dengan karya ilmiah terbanyak
        yang berstatus terpublish (accepted).
*/
{
    int maks = 0;
    addressP pn = LP.first;
    while (pn != NULL) {
        int jumlah = hitungPaperAccepted(LPa, T, pn->info.idPenulis);
        if (jumlah > maks) {
            maks = jumlah;
        }
        pn = pn->next;
    }

    if (maks == 0) {
        cout << "Belum ada paper yang terpublish (accepted)." << endl;
        return;
    }

    cout << "Penulis dengan karya ilmiah terpublish terbanyak (" << maks << " paper):" << endl;
    pn = LP.first;
    while (pn != NULL) {
        if (hitungPaperAccepted(LPa, T, pn->info.idPenulis) == maks) {
            cout << "\n" << pn->info.idPenulis << " | " << pn->info.nama << " | "
                 << pn->info.institusi << " | " << pn->info.email << endl;
            addressPaper p = LPa.first;
            while (p != NULL) {
                if (adaAccepted(T.root, p->info.idPaper, pn->info.idPenulis)) {
                    cout << "   - " << p->info.idPaper << " | " << p->info.judul << endl;
                }
                p = p->next;
            }
        }
        pn = pn->next;
    }
}

void bonus2(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menampilkan paper yang belum mendapatkan keputusan review
        (status submitted atau under review).
*/
{
    int jumlah = 0;
    tampilBelumDiputuskan(T.root, LPa, LP, jumlah);
    if (jumlah == 0) {
        cout << "Semua pengajuan sudah mendapat keputusan review." << endl;
    } else {
        cout << "\nTotal " << jumlah << " pengajuan belum mendapat keputusan." << endl;
    }
}

void bonus3(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menampilkan riwayat transaksi pengajuan berdasarkan nama penulis.
*/
{
    string cari;
    cout << "Nama penulis: ";
    cin.ignore();
    getline(cin, cari);
    if (cari == "") {
        cout << "Nama tidak boleh kosong." << endl;
        return;
    }

    bool ditemukan = false;
    addressP pn = LP.first;
    while (pn != NULL) {
        if (mengandung(pn->info.nama, cari)) {
            ditemukan = true;
            cout << "\n" << pn->info.idPenulis << " | " << pn->info.nama << " | " << pn->info.institusi << endl;
            int jumlah = 0;
            long long total = 0;
            tampilTransaksi(T.root, pn->info.idPenulis, LPa, jumlah, total);
            if (jumlah == 0) {
                cout << "   (belum ada transaksi pengajuan)" << endl;
            } else {
                cout << "   Total " << jumlah << " transaksi, biaya ";
                cetakRupiah(total);
                cout << endl;
            }
        }
        pn = pn->next;
    }
    if (!ditemukan) {
        cout << "Penulis dengan nama tersebut tidak ditemukan." << endl;
    }
}