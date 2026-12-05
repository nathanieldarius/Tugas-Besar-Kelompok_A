#include "../header/khusus.h"

Pengajuan antrean[100];   // pengajuan yang sudah diajukan (khusus1) tetapi belum disimpan ke BST (khusus2)
int jumlahAntrean = 0;

/* ---------- fungsi bantu ---------- */

void cetakAngkaTitik(long long n)
/* I.S. n >= 0
   F.S. n ditampilkan dengan titik pemisah ribuan */
{
    if (n >= 1000) {
        cetakAngkaTitik(n / 1000);
        cout << ".";
        if (n % 1000 < 100) {
            cout << "0";
        }
        if (n % 1000 < 10) {
            cout << "0";
        }
        cout << n % 1000;
    } else {
        cout << n;
    }
}

void cetakRupiah(long long n)
{
    cout << "Rp ";
    cetakAngkaTitik(n);
}

string hurufKecil(string s)
{
    int n = s.length();
    for (int i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

bool mengandung(string teks, string kata)
{
    teks = hurufKecil(teks);
    kata = hurufKecil(kata);
    int n = teks.length();
    int m = kata.length();
    int i = 0;
    while (i + m <= n) {
        int j = 0;
        while (j < m && teks[i + j] == kata[j]) {
            j++;
        }
        if (j == m) {
            return true;
        }
        i++;
    }
    return false;
}

string judulPaper(ListPaper &LPa, string idPaper)
{
    addressPaper p = findElm(LPa, idPaper);
    if (p == NULL) {
        return "-";
    }
    return p->info.judul;
}

string namaPenulis(ListPenulis &LP, string idPenulis)
{
    addressP p = findElm(LP, idPenulis);
    if (p == NULL) {
        return "-";
    }
    return p->info.nama;
}

bool bacaAngka(string prompt, int &x)
/* F.S. true jika angka berhasil dibaca; jika bukan angka, input dipulihkan dan hasil false */
{
    cout << prompt;
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

int urutStatus(string status)
/* submitted < under review < keputusan akhir (accepted/rejected); -1 jika tidak dikenal */
{
    if (status == "submitted") {
        return 0;
    } else if (status == "under review") {
        return 1;
    } else if (status == "accepted" || status == "rejected") {
        return 2;
    }
    return -1;
}

string namaStatus(int pilihan)
{
    if (pilihan == 1) {
        return "submitted";
    } else if (pilihan == 2) {
        return "under review";
    } else if (pilihan == 3) {
        return "accepted";
    } else if (pilihan == 4) {
        return "rejected";
    }
    return "";
}

void kumpulJurnal(addressN P, string daftar[], int &n)
/* F.S. daftar berisi nama jurnal/konferensi yang berbeda pada BST; n = jumlahnya (maksimal 100) */
{
    if (P != NULL) {
        kumpulJurnal(P->left, daftar, n);
        int i = 0;
        while (i < n && daftar[i] != P->info.namaJurnal) {
            i++;
        }
        if (i == n && n < 100) {
            daftar[n] = P->info.namaJurnal;
            n++;
        }
        kumpulJurnal(P->right, daftar, n);
    }
}

bool adaPaperJurnal(addressN P, string idPaper, string jurnal)
/* F.S. true jika paper pernah diajukan ke jurnal/konferensi tersebut */
{
    if (P == NULL) {
        return false;
    }
    if (P->info.idPaper == idPaper && P->info.namaJurnal == jurnal) {
        return true;
    }
    return adaPaperJurnal(P->left, idPaper, jurnal) || adaPaperJurnal(P->right, idPaper, jurnal);
}

long long totalBiayaJurnal(addressN P, string jurnal)
/* F.S. mengembalikan jumlah biaya seluruh pengajuan ke jurnal/konferensi tersebut */
{
    if (P == NULL) {
        return 0;
    }
    long long total = totalBiayaJurnal(P->left, jurnal) + totalBiayaJurnal(P->right, jurnal);
    if (P->info.namaJurnal == jurnal) {
        total = total + P->info.biaya;
    }
    return total;
}

void tampilByStatus(addressN P, string status, ListPaper &LPa, ListPenulis &LP, int &jumlah)
/* F.S. menampilkan (in-order) semua pengajuan dengan status tertentu; jumlah bertambah tiap data */
{
    if (P != NULL) {
        tampilByStatus(P->left, status, LPa, LP, jumlah);
        if (P->info.status == status) {
            cout << "  " << P->info.idPaper << " | " << judulPaper(LPa, P->info.idPaper)
                 << " | " << P->info.namaJurnal
                 << " | Pengaju: " << namaPenulis(LP, P->info.idPenulis) << " | ";
            cetakRupiah(P->info.biaya);
            cout << endl;
            jumlah++;
        }
        tampilByStatus(P->right, status, LPa, LP, jumlah);
    }
}

/* ---------- fitur khusus ---------- */

void khusus1(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Mengajukan karya ilmiah ke jurnal/konferensi dengan memilih paper dan
        penulis pengaju yang terdaftar dalam hubungan kepengarangan paper tersebut.
*/
{
    if (isEmpty(LPa)) {
        cout << "Belum ada paper." << endl;
        return;
    }
    if (jumlahAntrean == 100) {
        cout << "Antrean pengajuan penuh. Simpan dulu ke BST." << endl;
        return;
    }

    cout << "Daftar paper:" << endl;
    addressPaper p = LPa.first;
    while (p != NULL) {
        cout << "  " << p->info.idPaper << " | " << p->info.judul << endl;
        p = p->next;
    }
    string idPaper;
    cout << "Pilih ID paper: ";
    cin >> idPaper;
    addressPaper pa = findElm(LPa, idPaper);
    if (pa == NULL) {
        cout << "Paper tidak ditemukan." << endl;
        return;
    }
    if (isEmpty(pa->LK)) {
        cout << "Paper ini belum memiliki penulis terdaftar." << endl;
        return;
    }

    cout << "Penulis terdaftar pada paper ini:" << endl;
    printInfo(pa->LK);
    string idPenulis;
    cout << "Pilih ID penulis pengaju: ";
    cin >> idPenulis;
    if (findElm(pa->LK, idPenulis) == NULL) {
        cout << "Penulis tidak terdaftar pada kepengarangan paper ini." << endl;
        return;
    }

    string jurnal;
    cout << "Nama jurnal/konferensi: ";
    cin.ignore();
    getline(cin, jurnal);
    if (jurnal == "") {
        cout << "Nama jurnal/konferensi tidak boleh kosong." << endl;
        return;
    }
    int biaya;
    if (!bacaAngka("Biaya pengajuan: ", biaya)) {
        cout << "Biaya harus berupa angka." << endl;
        return;
    }
    if (biaya < 0) {
        cout << "Biaya tidak boleh negatif." << endl;
        return;
    }

    if (findNode(T, idPaper, idPenulis, jurnal) != NULL) {
        cout << "Pengajuan yang sama sudah tercatat di riwayat." << endl;
        return;
    }
    for (int i = 0; i < jumlahAntrean; i++) {
        if (antrean[i].idPaper == idPaper && antrean[i].idPenulis == idPenulis && antrean[i].namaJurnal == jurnal) {
            cout << "Pengajuan yang sama sudah diajukan dan menunggu disimpan." << endl;
            return;
        }
    }

    antrean[jumlahAntrean].idPaper = idPaper;
    antrean[jumlahAntrean].idPenulis = idPenulis;
    antrean[jumlahAntrean].namaJurnal = jurnal;
    antrean[jumlahAntrean].biaya = biaya;
    antrean[jumlahAntrean].status = "submitted";
    jumlahAntrean++;
    cout << "Pengajuan berhasil diajukan dengan status submitted." << endl;
    cout << "Gunakan menu 'Simpan riwayat pengajuan ke BST' untuk mencatatnya." << endl;
}

void khusus2(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menyimpan riwayat pengajuan paper ke BST berdasarkan biaya pengajuan.
*/
{
    if (jumlahAntrean == 0) {
        cout << "Tidak ada pengajuan yang menunggu disimpan. Ajukan paper terlebih dahulu." << endl;
        return;
    }

    int tersimpan = 0;
    for (int i = 0; i < jumlahAntrean; i++) {
        if (findNode(T, antrean[i].idPaper, antrean[i].idPenulis, antrean[i].namaJurnal) != NULL) {
            cout << "Dilewati (sudah ada): " << antrean[i].idPaper << " | " << antrean[i].namaJurnal << endl;
        } else {
            addressN node = createElemen(antrean[i]);
            insertNode(T, node);
            cout << "Tersimpan: " << antrean[i].idPaper << " | " << judulPaper(LPa, antrean[i].idPaper)
                 << " | " << antrean[i].namaJurnal << " | ";
            cetakRupiah(antrean[i].biaya);
            cout << endl;
            tersimpan++;
        }
    }
    jumlahAntrean = 0;
    cout << tersimpan << " pengajuan disimpan. Total riwayat: " << jumlahNode(T)
         << " (tinggi BST " << tinggiBST(T) << ")." << endl;
}

void khusus3(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Memperbarui status pengajuan karya ilmiah
        (submitted, under review, accepted, rejected).
*/
{
    if (isEmpty(T)) {
        cout << "Belum ada riwayat pengajuan." << endl;
        return;
    }

    string idPaper, idPenulis, jurnal;
    cout << "ID paper   : ";
    cin >> idPaper;
    cout << "ID penulis : ";
    cin >> idPenulis;
    cout << "Nama jurnal/konferensi: ";
    cin.ignore();
    getline(cin, jurnal);
    addressN P = findNode(T, idPaper, idPenulis, jurnal);
    if (P == NULL) {
        cout << "Pengajuan tidak ditemukan." << endl;
        return;
    }

    cout << "Status saat ini: " << P->info.status << endl;
    int lama = urutStatus(P->info.status);
    if (lama == 2) {
        cout << "Pengajuan sudah mendapat keputusan akhir dan tidak dapat diubah lagi." << endl;
        return;
    }

    cout << "Status baru: 1. submitted  2. under review  3. accepted  4. rejected" << endl;
    int pilihan;
    if (!bacaAngka("Pilih: ", pilihan) || namaStatus(pilihan) == "") {
        cout << "Pilihan tidak valid." << endl;
        return;
    }
    string baru = namaStatus(pilihan);
    if (urutStatus(baru) <= lama) {
        cout << "Status hanya dapat maju: submitted -> under review -> accepted/rejected." << endl;
        return;
    }

    P->info.status = baru;   // key BST (biaya) tidak berubah sehingga posisi node tetap valid
    cout << "Status diperbarui menjadi " << baru << "." << endl;
}

void khusus4(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menampilkan informasi jurnal/konferensi dengan jumlah karya ilmiah
        dan pendapatan (total biaya pengajuan) terbanyak.
*/
{
    if (isEmpty(T)) {
        cout << "Belum ada riwayat pengajuan." << endl;
        return;
    }

    string daftar[100];
    int karya[100];
    long long uang[100];
    int n = 0;
    kumpulJurnal(T.root, daftar, n);

    int maksKarya = 0;
    long long maksUang = 0;
    cout << "Rekap jurnal/konferensi:" << endl;
    for (int i = 0; i < n; i++) {
        karya[i] = 0;
        addressPaper p = LPa.first;
        while (p != NULL) {
            if (adaPaperJurnal(T.root, p->info.idPaper, daftar[i])) {
                karya[i]++;
            }
            p = p->next;
        }
        uang[i] = totalBiayaJurnal(T.root, daftar[i]);

        cout << "  " << daftar[i] << " | " << karya[i] << " karya ilmiah | ";
        cetakRupiah(uang[i]);
        cout << endl;

        if (karya[i] > maksKarya) {
            maksKarya = karya[i];
        }
        if (uang[i] > maksUang) {
            maksUang = uang[i];
        }
    }

    cout << "\nKarya ilmiah terbanyak (" << maksKarya << " paper):" << endl;
    for (int i = 0; i < n; i++) {
        if (karya[i] == maksKarya) {
            cout << "  - " << daftar[i] << endl;
        }
    }
    cout << "Pendapatan terbanyak (";
    cetakRupiah(maksUang);
    cout << "):" << endl;
    for (int i = 0; i < n; i++) {
        if (uang[i] == maksUang) {
            cout << "  - " << daftar[i] << endl;
        }
    }
}

void khusus5(ListPaper &LPa, ListPenulis &LP, BST &T)
/* I.S. -
   F.S. Menampilkan semua karya ilmiah berdasarkan status pengajuan.
*/
{
    if (isEmpty(T)) {
        cout << "Belum ada riwayat pengajuan." << endl;
        return;
    }

    cout << "Status: 1. submitted  2. under review  3. accepted  4. rejected  5. semua" << endl;
    int pilihan;
    if (!bacaAngka("Pilih: ", pilihan) || pilihan < 1 || pilihan > 5) {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    int awal = pilihan;
    int akhir = pilihan;
    if (pilihan == 5) {
        awal = 1;
        akhir = 4;
    }
    for (int s = awal; s <= akhir; s++) {
        string status = namaStatus(s);
        cout << "\n== " << status << " ==" << endl;
        int jumlah = 0;
        tampilByStatus(T.root, status, LPa, LP, jumlah);
        if (jumlah == 0) {
            cout << "  (tidak ada)" << endl;
        }
    }
}