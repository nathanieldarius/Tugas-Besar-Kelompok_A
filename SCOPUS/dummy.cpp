#include "dummy.h"

void appendKepengarangan(ListPaper &LPa, ListPenulis &LP, string idPaper, string idPenulis, int urutan, string peran)
/* I.S. paper dengan id paper dan penulis dengan id penulis tersedia
   F.S. relasi kepengarangan baru ditambahkan ke paper dan terhubung ke penulis */
{
    addressPaper parent = findElm(LPa, idPaper);
    addressP child = findElm(LP, idPenulis);
    infotypeK info;
    info.urutan = urutan;
    info.peran = peran;
    addressK node = createElemen(info, child);
    insertLast(parent->LK, node);
}

Pengajuan makePengajuan(string idPaper, string idPenulis, string jurnal, int biaya, string status)
/* I.S. seluruh komponen pengajuan terdefinisi
   F.S. mengembalikan data pengajuan */
{
    Pengajuan info;
    info.idPaper = idPaper;
    info.idPenulis = idPenulis;
    info.namaJurnal = jurnal;
    info.biaya = biaya;
    info.status = status;
    return info;
}

void dummyPenulis(ListPenulis &LP)
/* I.S. LP terdefinisi dan kosong
   F.S. LP berisi 5 penulis dalam SLL */
{
    infotypeP data[5] = {
        {"PN01", "Andi Saputra", "Telkom University", "andi@telkomuniversity.ac.id"},
        {"PN02", "Budi Santoso", "Institut Teknologi Bandung", "budi@itb.ac.id"},
        {"PN03", "Citra Lestari", "Universitas Indonesia", "citra@ui.ac.id"},
        {"PN04", "Dinda Putri", "Telkom University", "dinda@telkomuniversity.ac.id"},
        {"PN05", "Eko Pratama", "Universitas Gadjah Mada", "eko@ugm.ac.id"}
    };

    for (int i = 0; i < 5; i++) {
        addressP node = createElemen(data[i]);
        insertLast(LP, node);
    }
}

void dummyPaper(ListPaper &LPa)
/* I.S. LPa terdefinisi dan kosong
   F.S. LPa berisi 5 paper dalam DLL */
{
    infotypePaper data[5] = {
        {"PP01", "Deteksi Anomali pada Jaringan IoT", "Internet of Things", 2024},
        {"PP02", "Analisis Sentimen Ulasan Aplikasi", "Machine Learning", 2023},
        {"PP03", "Optimasi Query pada Basis Data Terdistribusi", "Basis Data", 2025},
        {"PP04", "Klasifikasi Citra Medis dengan CNN", "Computer Vision", 2024},
        {"PP05", "Sistem Rekomendasi Berbasis Graf", "Data Mining", 2022}
    };

    for (int i = 0; i < 5; i++) {
        addressPaper node = createElemen(data[i]);
        insertLast(LPa, node);
    }
}

void dummyKepengarangan(ListPaper &LPa, ListPenulis &LP)
/* I.S. LPa berisi 5 paper dan LP berisi 5 penulis
   F.S. kepengarangan terhubung ke penulis; total 10 relasi */
{
    addressPaper parent = LPa.first;
    while (parent != NULL) {
        CreateList(parent->LK);
        parent = parent->next;
    }

    appendKepengarangan(LPa, LP, "PP01", "PN01", 1, "penulis utama");
    appendKepengarangan(LPa, LP, "PP01", "PN02", 2, "anggota");
    appendKepengarangan(LPa, LP, "PP02", "PN03", 1, "penulis utama");
    appendKepengarangan(LPa, LP, "PP02", "PN01", 2, "anggota");
    appendKepengarangan(LPa, LP, "PP03", "PN02", 1, "penulis utama");
    appendKepengarangan(LPa, LP, "PP03", "PN04", 2, "anggota");
    appendKepengarangan(LPa, LP, "PP04", "PN04", 1, "penulis utama");
    appendKepengarangan(LPa, LP, "PP04", "PN05", 2, "anggota");
    appendKepengarangan(LPa, LP, "PP05", "PN05", 1, "penulis utama");
    appendKepengarangan(LPa, LP, "PP05", "PN03", 2, "anggota");
}

void dummyPengajuan(BST &T)
/* I.S. T terdefinisi dan kosong
   F.S. T berisi 10 data pengajuan paper */
{
    Pengajuan data[10] = {
        makePengajuan("PP01", "PN01", "IEEE IoT Journal", 1500000, "accepted"),
        makePengajuan("PP01", "PN02", "ICACSIS Conference", 800000, "rejected"),
        makePengajuan("PP02", "PN03", "Jurnal Informatika", 500000, "under review"),
        makePengajuan("PP02", "PN01", "IEEE IoT Journal", 1500000, "accepted"),
        makePengajuan("PP03", "PN02", "ICACSIS Conference", 800000, "accepted"),
        makePengajuan("PP03", "PN04", "Jurnal Informatika", 500000, "rejected"),
        makePengajuan("PP04", "PN04", "Elsevier Medical AI", 2500000, "under review"),
        makePengajuan("PP04", "PN05", "ICACSIS Conference", 800000, "submitted"),
        makePengajuan("PP05", "PN05", "Jurnal Informatika", 500000, "rejected"),
        makePengajuan("PP05", "PN03", "Elsevier Medical AI", 2500000, "accepted")
    };

    for (int i = 0; i < 10; i++) {
        addressN node = createElemen(data[i]);
        insertNode(T, node);
    }
}