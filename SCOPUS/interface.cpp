#include "interface.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"

/* ---------- fungsi bantu input ---------- */

int bacaPilihan()
/* F.S. mengembalikan angka pilihan menu, atau -1 jika input bukan angka, atau 0 jika input ditutup */
{
    int p;
    cin >> p;
    if (cin.fail()) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return p;
}

void bersihkanInput()
/* F.S. jika input sebelumnya gagal dibaca (mis. huruf pada kolom angka), cin dipulihkan */
{
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

bool adaAt(string s)
/* F.S. true jika s mengandung karakter '@' */
{
    int n = s.length();
    for (int i = 0; i < n; i++) {
        if (s[i] == '@') {
            return true;
        }
    }
    return false;
}

string kecilkan(string s)
/* F.S. mengembalikan s dengan semua huruf kapital diubah menjadi huruf kecil */
{
    int n = s.length();
    for (int i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

bool statusValid(string s)
{
    return s == "submitted" || s == "under review" || s == "accepted" || s == "rejected";
}

bool peranValid(string s)
{
    return s == "penulis utama" || s == "anggota";
}

/* ---------- penelusuran BST ---------- */

bool adaPengajuanPaper(addressN P, string idPaper)
{
    if (P == NULL) {
        return false;
    }
    if (P->info.idPaper == idPaper) {
        return true;
    }
    return adaPengajuanPaper(P->left, idPaper) || adaPengajuanPaper(P->right, idPaper);
}

bool adaPengajuanPenulis(addressN P, string idPenulis)
{
    if (P == NULL) {
        return false;
    }
    if (P->info.idPenulis == idPenulis) {
        return true;
    }
    return adaPengajuanPenulis(P->left, idPenulis) || adaPengajuanPenulis(P->right, idPenulis);
}

bool adaPengajuanPaperPenulis(addressN P, string idPaper, string idPenulis)
{
    if (P == NULL) {
        return false;
    }
    if (P->info.idPaper == idPaper && P->info.idPenulis == idPenulis) {
        return true;
    }
    return adaPengajuanPaperPenulis(P->left, idPaper, idPenulis)
        || adaPengajuanPaperPenulis(P->right, idPaper, idPenulis);
}

/* ---------- fungsi bantu tampilan ---------- */

void tampilPaper(addressPaper P)
{
    cout << P->info.idPaper << " | " << P->info.judul << " | "
         << P->info.bidang << " | " << P->info.tahun << endl;
    printInfo(P->LK);
}

void tampilPengajuan(addressN P)
{
    cout << P->info.idPaper << " | " << P->info.idPenulis << " | " << P->info.namaJurnal
         << " | Biaya " << P->info.biaya << " | " << P->info.status << endl;
}

/* ---------- penghapusan elemen berdasarkan alamat ---------- */

void hapusElemenPaper(ListPaper &LPa, addressPaper target)
{
    addressPaper P;
    if (target == LPa.first) {
        deleteFirst(LPa, P);
    } else if (target == LPa.last) {
        deleteLast(LPa, P);
    } else {
        deleteAfter(LPa, target->prev, P);
    }
    dealokasi(P);   // seluruh kepengarangan milik paper ikut dihapus
}

void hapusElemenPenulis(ListPenulis &LP, addressP target)
{
    addressP P;
    if (target == LP.first) {
        deleteFirst(LP, P);
    } else {
        addressP prec = LP.first;
        while (prec->next != target) {
            prec = prec->next;
        }
        deleteAfter(LP, prec, P);
    }
    dealokasi(P);
}

void hapusElemenKepengarangan(ListKepengarangan &LK, addressK target)
{
    addressK P;
    if (target == LK.first) {
        deleteFirst(LK, P);
    } else {
        addressK prec = LK.first;
        while (prec->next != target) {
            prec = prec->next;
        }
        deleteAfter(LK, prec, P);
    }
    dealokasi(P);   // penulis yang ditunjuk tidak ikut dihapus
}

/* ---------- fitur umum: Paper ---------- */

void tambahPaper(ListPaper &LPa)
{
       infotypePaper x;
    cout << "ID paper : ";
    cin >> x.idPaper;
    if (findElm(LPa, x.idPaper) != NULL) {
        cout << "ID paper sudah ada." << endl;
        return;
    }
    cin.ignore();
    cout << "Judul    : ";
    getline(cin, x.judul);
    cout << "Bidang   : ";
    getline(cin, x.bidang);
    cout << "Tahun    : ";
    cin >> x.tahun;
    if (cin.fail()) {
        bersihkanInput();
        cout << "Input tidak valid (tahun harus angka)." << endl;
        return;
    }
    if (x.judul == "") {
        cout << "Judul tidak boleh kosong." << endl;
        return;
    }
    if (x.tahun < 1900 || x.tahun > 2100) {
        cout << "Tahun tidak valid." << endl;
        return;
    }

    cout << "Posisi: 1. Awal  2. Akhir  3. Setelah paper tertentu" << endl;
    cout << "Pilih: ";
    int pos = bacaPilihan();
    addressPaper P = createElemen(x);
    if (pos == 1) {
        insertFirst(LPa, P);
    } else if (pos == 3) {
        string id;
        cout << "ID paper sebelumnya: ";
        cin >> id;
        addressPaper prec = findElm(LPa, id);
        if (prec == NULL) {
            cout << "Paper sebelumnya tidak ditemukan." << endl;
            dealokasi(P);
            return;
        }
        insertAfter(LPa, prec, P);
    } else {
        insertLast(LPa, P);
    }
    cout << "Paper berhasil ditambahkan." << endl;
}

void cariPaper(ListPaper &LPa)
{
    string id;
    cout << "ID paper: ";
    cin >> id;
    addressPaper P = findElm(LPa, id);
    if (P == NULL) {
        cout << "Paper tidak ditemukan." << endl;
    } else {
        tampilPaper(P);
    }
}

void ubahPaper(ListPaper &LPa)
{
    string id, judul, bidang;
    int tahun;
    cout << "ID paper yang diubah: ";
    cin >> id;
    addressPaper P = findElm(LPa, id);
    if (P == NULL) {
        cout << "Paper tidak ditemukan." << endl;
        return;
    }
    cin.ignore();
    cout << "Judul baru  : ";
    getline(cin, judul);
    cout << "Bidang baru : ";
    getline(cin, bidang);
    cout << "Tahun baru  : ";
    cin >> tahun;
    if (cin.fail()) {
        bersihkanInput();
        cout << "Tahun harus angka. Perubahan dibatalkan." << endl;
        return;
    }
    if (judul == "" || tahun < 1900 || tahun > 2100) {
        cout << "Data tidak valid. Perubahan dibatalkan." << endl;
        return;
    }
    P->info.judul = judul;
    P->info.bidang = bidang;
    P->info.tahun = tahun;
    cout << "Data paper diperbarui." << endl;
}

void hapusPaper(ListPaper &LPa, BST &T)
{
    string id;
    cout << "ID paper yang dihapus: ";
    cin >> id;
    addressPaper P = findElm(LPa, id);
    if (P == NULL) {
        cout << "Paper tidak ditemukan." << endl;
        return;
    }
    if (adaPengajuanPaper(T.root, id)) {
        cout << "Paper tidak dapat dihapus karena sudah memiliki riwayat pengajuan." << endl;
        return;
    }
    hapusElemenPaper(LPa, P);
    cout << "Paper beserta daftar kepengarangannya dihapus." << endl;
}

/* ---------- fitur umum: Penulis ---------- */

void tambahPenulis(ListPenulis &LP)
{
        infotypeP x;
    cout << "ID penulis : ";
    cin >> x.idPenulis;
    if (findElm(LP, x.idPenulis) != NULL) {
        cout << "ID penulis sudah ada." << endl;
        return;
    }
    cin.ignore();
    cout << "Nama       : ";
    getline(cin, x.nama);
    cout << "Institusi  : ";
    getline(cin, x.institusi);
    cout << "Email      : ";
    cin >> x.email;
    if (x.nama == "") {
        cout << "Nama tidak boleh kosong." << endl;
        return;
    }
    if (!adaAt(x.email)) {
        cout << "Format email tidak valid." << endl;
        return;
    }

    cout << "Posisi: 1. Awal  2. Akhir  3. Setelah penulis tertentu" << endl;
    cout << "Pilih: ";
    int pos = bacaPilihan();
    addressP P = createElemen(x);
    if (pos == 1) {
        insertFirst(LP, P);
    } else if (pos == 3) {
        string id;
        cout << "ID penulis sebelumnya: ";
        cin >> id;
        addressP prec = findElm(LP, id);
        if (prec == NULL) {
            cout << "Penulis sebelumnya tidak ditemukan." << endl;
            dealokasi(P);
            return;
        }
        insertAfter(LP, prec, P);
    } else {
        insertLast(LP, P);
    }
    cout << "Penulis berhasil ditambahkan." << endl;
}

void cariPenulis(ListPenulis &LP)
{
    string id;
    cout << "ID penulis: ";
    cin >> id;
    addressP P = findElm(LP, id);
    if (P == NULL) {
        cout << "Penulis tidak ditemukan." << endl;
    } else {
        cout << P->info.idPenulis << " | " << P->info.nama << " | "
             << P->info.institusi << " | " << P->info.email << endl;
    }
}

void ubahPenulis(ListPenulis &LP)
{
    string id, nama, institusi, email;
    cout << "ID penulis yang diubah: ";
    cin >> id;
    addressP P = findElm(LP, id);
    if (P == NULL) {
        cout << "Penulis tidak ditemukan." << endl;
        return;
    }
    cin.ignore();
    cout << "Nama baru      : ";
    getline(cin, nama);
    cout << "Institusi baru : ";
    getline(cin, institusi);
    cout << "Email baru     : ";
    cin >> email;
    if (nama == "" || !adaAt(email)) {
        cout << "Data tidak valid. Perubahan dibatalkan." << endl;
        return;
    }
    P->info.nama = nama;
    P->info.institusi = institusi;
    P->info.email = email;
    cout << "Data penulis diperbarui." << endl;
}

void hapusPenulis(ListPaper &LPa, ListPenulis &LP, BST &T)
{
    string id;
    cout << "ID penulis yang dihapus: ";
    cin >> id;
    addressP P = findElm(LP, id);
    if (P == NULL) {
        cout << "Penulis tidak ditemukan." << endl;
        return;
    }
    if (isPenulisUsed(LPa, P)) {
        cout << "Penulis tidak dapat dihapus karena masih terdaftar pada kepengarangan suatu paper." << endl;
        return;
    }
    if (adaPengajuanPenulis(T.root, id)) {
        cout << "Penulis tidak dapat dihapus karena memiliki riwayat pengajuan." << endl;
        return;
    }
    hapusElemenPenulis(LP, P);
    cout << "Penulis dihapus." << endl;
}

/* ---------- fitur umum: Kepengarangan ---------- */

void tampilKepengarangan(ListPaper &LPa)
{
    string id;
    cout << "ID paper: ";
    cin >> id;
    addressPaper P = findElm(LPa, id);
    if (P == NULL) {
        cout << "Paper tidak ditemukan." << endl;
    } else {
        tampilPaper(P);
    }
}

void tambahKepengarangan(ListPaper &LPa, ListPenulis &LP)
{
    string idPaper, idPenulis;
    cout << "ID paper   : ";
    cin >> idPaper;
    cout << "ID penulis : ";
    cin >> idPenulis;
    addressPaper pa = findElm(LPa, idPaper);
    addressP pn = findElm(LP, idPenulis);
    if (pa == NULL || pn == NULL) {
        cout << "Paper atau penulis tidak ditemukan." << endl;
        return;
    }
    if (findElm(pa->LK, idPenulis) != NULL) {
        cout << "Penulis sudah terdaftar pada paper ini." << endl;
        return;
    }

    infotypeK x = inputKepengarangan();
    if (cin.fail()) {
        bersihkanInput();
        cout << "Urutan harus angka." << endl;
        return;
    }
    x.peran = kecilkan(x.peran);
    if (x.urutan < 1) {
        cout << "Urutan harus 1 atau lebih." << endl;
        return;
    }
    if (!peranValid(x.peran)) {
        cout << "Peran harus 'penulis utama' atau 'anggota'." << endl;
        return;
    }
    addressK q = pa->LK.first;
    while (q != NULL) {
        if (q->info.urutan == x.urutan) {
            cout << "Urutan " << x.urutan << " sudah dipakai penulis lain." << endl;
            return;
        }
        if (x.peran == "penulis utama" && q->info.peran == "penulis utama") {
            cout << "Paper ini sudah memiliki penulis utama." << endl;
            return;
        }
        q = q->next;
    }

    // sisipkan agar daftar tetap terurut menurut urutan penulis
    addressK P = createElemen(x, pn);
    if (isEmpty(pa->LK) || x.urutan < pa->LK.first->info.urutan) {
        insertFirst(pa->LK, P);
    } else {
        addressK prec = pa->LK.first;
        while (prec->next != NULL && prec->next->info.urutan < x.urutan) {
            prec = prec->next;
        }
        insertAfter(pa->LK, prec, P);
    }
    cout << "Penulis ditambahkan ke paper." << endl;
}

void hapusKepengarangan(ListPaper &LPa, BST &T)
{
    string idPaper, idPenulis;
    cout << "ID paper   : ";
    cin >> idPaper;
    cout << "ID penulis : ";
    cin >> idPenulis;
    addressPaper pa = findElm(LPa, idPaper);
    if (pa == NULL) {
        cout << "Paper tidak ditemukan." << endl;
        return;
    }
    addressK k = findElm(pa->LK, idPenulis);
    if (k == NULL) {
        cout << "Penulis tidak terdaftar pada paper ini." << endl;
        return;
    }
    if (adaPengajuanPaperPenulis(T.root, idPaper, idPenulis)) {
        cout << "Tidak dapat dihapus: penulis ini tercatat sebagai pengaju paper tersebut." << endl;
        return;
    }
    hapusElemenKepengarangan(pa->LK, k);
    cout << "Penulis dikeluarkan dari paper." << endl;
}

void cariPaperByPenulis(ListPaper &LPa, ListPenulis &LP)
{
    string id;
    cout << "ID penulis: ";
    cin >> id;
    addressP pn = findElm(LP, id);
    if (pn == NULL) {
        cout << "Penulis tidak ditemukan." << endl;
        return;
    }
    cout << "Paper yang ditulis " << pn->info.nama << ":" << endl;
    bool ada = false;
    addressPaper p = LPa.first;
    while (p != NULL) {
        addressK k = findElm(p->LK, id);
        if (k != NULL) {
            cout << "  " << p->info.idPaper << " | " << p->info.judul
                 << " | urutan " << k->info.urutan << " (" << k->info.peran << ")" << endl;
            ada = true;
        }
        p = p->next;
    }
    if (!ada) {
        cout << "  (belum menulis paper apa pun)" << endl;
    }
}

/* ---------- fitur umum: Pengajuan (BST) ---------- */

void tambahPengajuan(ListPaper &LPa, ListPenulis &LP, BST &T)
{
    infotypeN x = inputPengajuan();
    if (cin.fail()) {
        bersihkanInput();
        cout << "Biaya harus angka." << endl;
        return;
    }
    x.status = kecilkan(x.status);
    addressPaper pa = findElm(LPa, x.idPaper);
    if (pa == NULL) {
        cout << "Paper tidak ditemukan." << endl;
        return;
    }
    if (findElm(LP, x.idPenulis) == NULL) {
        cout << "Penulis tidak ditemukan." << endl;
        return;
    }
    if (findElm(pa->LK, x.idPenulis) == NULL) {
        cout << "Penulis pengaju tidak terdaftar pada kepengarangan paper ini." << endl;
        return;
    }
    if (x.namaJurnal == "") {
        cout << "Nama jurnal/konferensi tidak boleh kosong." << endl;
        return;
    }
    if (x.biaya < 0) {
        cout << "Biaya tidak boleh negatif." << endl;
        return;
    }
    if (!statusValid(x.status)) {
        cout << "Status harus submitted, under review, accepted, atau rejected." << endl;
        return;
    }
    if (findNode(T, x.idPaper, x.idPenulis, x.namaJurnal) != NULL) {
        cout << "Pengajuan yang sama sudah tercatat." << endl;
        return;
    }
    addressN node = createElemen(x);
    insertNode(T, node);
    cout << "Pengajuan dicatat ke BST." << endl;
}

void cariPengajuan(BST &T)
{
    string idPaper, idPenulis, jurnal;
    cout << "ID paper   : ";
    cin >> idPaper;
    cout << "ID penulis : ";
    cin >> idPenulis;
    cout << "Nama jurnal/konferensi : ";
    cin.ignore();
    getline(cin, jurnal);
    addressN P = findNode(T, idPaper, idPenulis, jurnal);
    if (P == NULL) {
        cout << "Pengajuan tidak ditemukan." << endl;
    } else {
        tampilPengajuan(P);
    }
}

void hapusPengajuan(BST &T)
{
    string idPaper, idPenulis, jurnal;
    cout << "ID paper   : ";
    cin >> idPaper;
    cout << "ID penulis : ";
    cin >> idPenulis;
    cout << "Nama jurnal/konferensi : ";
    cin.ignore();
    getline(cin, jurnal);
    if (findNode(T, idPaper, idPenulis, jurnal) == NULL) {
        cout << "Pengajuan tidak ditemukan." << endl;
    } else {
        deletePengajuan(T, idPaper, idPenulis, jurnal);
        cout << "Pengajuan dihapus." << endl;
    }
}

/* ---------- menu ---------- */

void menu(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
    menu utama ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=== SCOPAS.ID ===" << endl;
        cout << "1. Fitur Umum" << endl;
        cout << "2. Fitur Khusus" << endl;
        cout << "3. Fitur Bonus" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            menuFiturUmum(LPa, LP, T);
        } else if (pilihan == 2) {
            menuFiturKhusus(LPa, LP, T);
        } else if (pilihan == 3) {
            menuFiturBonus(LPa, LP, T);
        } else if (pilihan == 0) {
            cout << "Terima kasih." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturUmum(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
    menu fitur umum ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- FITUR UMUM ---" << endl;
        cout << "1. Paper (parent)" << endl;
        cout << "2. Penulis (child)" << endl;
        cout << "3. Kepengarangan (relasi)" << endl;
        cout << "4. Pengajuan (BST)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            menuFiturUmumPaper(LPa, LP, T);
        } else if (pilihan == 2) {
            menuFiturUmumPenulis(LPa, LP, T);
        } else if (pilihan == 3) {
            menuFiturUmumKepengarangan(LPa, LP, T);
        } else if (pilihan == 4) {
            menuFiturUmumPengajuan(LPa, LP, T);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturUmumPaper(ListPaper &LPa, ListPenulis &LP, BST &T)
/* list paper, list penulis, dan BST terdefinisi,
    menu paper (parent) ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- PAPER ---" << endl;
        cout << "1. Tampilkan semua paper" << endl;
        cout << "2. Tambah paper" << endl;
        cout << "3. Cari paper" << endl;
        cout << "4. Ubah data paper" << endl;
        cout << "5. Hapus paper" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            printInfo(LPa);
        } else if (pilihan == 2) {
            tambahPaper(LPa);
        } else if (pilihan == 3) {
            cariPaper(LPa);
        } else if (pilihan == 4) {
            ubahPaper(LPa);
        } else if (pilihan == 5) {
            hapusPaper(LPa, T);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturUmumPenulis(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
    menu penulis (child) ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- PENULIS ---" << endl;
        cout << "1. Tampilkan semua penulis" << endl;
        cout << "2. Tambah penulis" << endl;
        cout << "3. Cari penulis" << endl;
        cout << "4. Ubah data penulis" << endl;
        cout << "5. Hapus penulis" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            printInfo(LP);
        } else if (pilihan == 2) {
            tambahPenulis(LP);
        } else if (pilihan == 3) {
            cariPenulis(LP);
        } else if (pilihan == 4) {
            ubahPenulis(LP);
        } else if (pilihan == 5) {
            hapusPenulis(LPa, LP, T);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturUmumKepengarangan(ListPaper &LPa, ListPenulis &LP, BST &T)
/* list paper, list penulis, dan BST terdefinisi,
   menu kepengarangan (relasi) ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- KEPENGARANGAN ---" << endl;
        cout << "1. Tampilkan semua paper beserta penulisnya" << endl;
        cout << "2. Tampilkan penulis suatu paper" << endl;
        cout << "3. Tambah penulis ke paper" << endl;
        cout << "4. Keluarkan penulis dari paper" << endl;
        cout << "5. Cari paper berdasarkan penulis" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            printInfo(LPa);
        } else if (pilihan == 2) {
            tampilKepengarangan(LPa);
        } else if (pilihan == 3) {
            tambahKepengarangan(LPa, LP);
        } else if (pilihan == 4) {
            hapusKepengarangan(LPa, T);
        } else if (pilihan == 5) {
            cariPaperByPenulis(LPa, LP);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturUmumPengajuan(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
    menu pengajuan (BST) ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- PENGAJUAN ---" << endl;
        cout << "1. Tambah pengajuan" << endl;
        cout << "2. Tampilkan in-order (biaya naik)" << endl;
        cout << "3. Tampilkan pre-order" << endl;
        cout << "4. Tampilkan post-order" << endl;
        cout << "5. Cari pengajuan" << endl;
        cout << "6. Hapus pengajuan" << endl;
        cout << "7. Biaya termurah dan termahal" << endl;
        cout << "8. Tinggi dan jumlah node" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            tambahPengajuan(LPa, LP, T);
        } else if (pilihan == 2) {
            printInOrder(T);
        } else if (pilihan == 3) {
            printPreOrder(T);
        } else if (pilihan == 4) {
            printPostOrder(T);
        } else if (pilihan == 5) {
            cariPengajuan(T);
        } else if (pilihan == 6) {
            hapusPengajuan(T);
        } else if (pilihan == 7) {
            if (isEmpty(T)) {
                cout << "BST kosong." << endl;
            } else {
                cout << "Termurah : ";
                tampilPengajuan(findMin(T));
                cout << "Termahal : ";
                tampilPengajuan(findMax(T));
            }
        } else if (pilihan == 8) {
            cout << "Tinggi: " << tinggiBST(T) << ", jumlah node: " << jumlahNode(T) << endl;
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturKhusus(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
   menu fitur khusus ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- FITUR KHUSUS ---" << endl;
        cout << "1. Ajukan paper ke jurnal/konferensi" << endl;
        cout << "2. Simpan riwayat pengajuan ke BST" << endl;
        cout << "3. Perbarui status pengajuan" << endl;
        cout << "4. Jurnal/konferensi dengan paper dan pendapatan terbanyak" << endl;
        cout << "5. Tampilkan paper berdasarkan status" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            khusus1(LPa, LP, T);
        } else if (pilihan == 2) {
            khusus2(LPa, LP, T);
        } else if (pilihan == 3) {
            khusus3(LPa, LP, T);
        } else if (pilihan == 4) {
            khusus4(LPa, LP, T);
        } else if (pilihan == 5) {
            khusus5(LPa, LP, T);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuFiturBonus(ListPaper &LPa, ListPenulis &LP, BST &T)
/*  list paper, list penulis, dan BST terdefinisi,
    menu fitur bonus ditampilkan dan pilihan pengguna diproses */
{
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n--- FITUR BONUS ---" << endl;
        cout << "1. Penulis dengan paper terpublish terbanyak" << endl;
        cout << "2. Paper yang belum mendapat keputusan review" << endl;
        cout << "3. Riwayat transaksi berdasarkan nama penulis" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        pilihan = bacaPilihan();
        if (pilihan == 1) {
            bonus1(LPa, LP, T);
        } else if (pilihan == 2) {
            bonus2(LPa, LP, T);
        } else if (pilihan == 3) {
            bonus3(LPa, LP, T);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}