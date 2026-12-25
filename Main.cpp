#include "Bst.h"

// I.S. pengguna siap memasukkan teks.
// F.S. satu baris teks yang diketik pengguna dikembalikan.
string bacaTeks(string label) {
    string s;
    cout << label << ": ";
    getline(cin, s);
    return s;
}

// I.S. pengguna siap memasukkan angka.
// F.S. bilangan >= 0 dikembalikan, atau -1 jika input tidak valid.
int bacaAngka(string label) {
    string s = bacaTeks(label);
    bool valid = s.length() > 0 && s.length() <= 6;
    int n = 0;
    for (char c : s) {
        if (c < '0' || c > '9') valid = false;
        else if (valid) n = n * 10 + (c - '0');
    }
    return valid ? n : -1;
}

// I.S. j adalah waktu dalam format HHMM.
// F.S. true dikembalikan jika jam dan menit berada dalam rentang valid.
bool jamValid(int j) {
    return j >= 0 && j / 100 < 24 && j % 100 < 60;
}

// I.S. LP dan BST terdefinisi.
// F.S. peserta baru masuk ke MLL dan BST jika NIM belum digunakan.
void tambahPeserta(ListParent &LP, adrNode &root) {
    Peserta x;
    x.nim = bacaTeks("NIM");
    x.nama = bacaTeks("Nama");
    x.instansi = bacaTeks("Instansi");
    x.isHadir = false;

    if (x.nim == "" || x.nama == "" || x.instansi == "" ||
        findParent(LP, x.nim) != NULL || findNode(root, x.nim) != NULL) {
        cout << "Data kosong atau NIM sudah ada." << endl;
    } else {
        elmParent *P = alokasiParent(x);
        insertFirstParent(LP, P);
        insertNode(root, alokasiNode(P));
        cout << "Peserta berhasil ditambahkan." << endl;
    }
}

// I.S. LC terdefinisi.
// F.S. sesi baru masuk ke list child jika seluruh datanya valid.
void tambahSesi(ListChild &LC) {
    Sesi s;
    s.kode = bacaTeks("Kode");
    s.judul = bacaTeks("Judul");
    s.pembicara = bacaTeks("Pembicara");
    s.ruang = bacaTeks("Ruang");
    s.jamMulai = bacaAngka("Jam mulai (HHMM)");
    s.jamSelesai = bacaAngka("Jam selesai (HHMM)");
    s.kuota = bacaAngka("Kuota");
    s.kuotaMinimal = bacaAngka("Kuota minimal");

    if (s.kode == "" || s.judul == "" || findChild(LC, s.kode) != NULL ||
        !jamValid(s.jamMulai) || !jamValid(s.jamSelesai) ||
        s.jamMulai >= s.jamSelesai || s.kuota <= 0 ||
        s.kuotaMinimal < 0 || s.kuotaMinimal > s.kuota) {
        cout << "Data sesi tidak valid." << endl;
    } else {
        insertLastChild(LC, alokasiChild(s));
        cout << "Sesi berhasil ditambahkan." << endl;
    }
}

// I.S. list dan tree kosong.
// F.S. list peserta, list sesi, relasi, dan BST terisi data dummy pengujian.
void isiDataDummy(ListParent &LP, ListChild &LC, adrNode &root) {
    insertLastChild(LC, alokasiChild({"S1", "Kecerdasan Buatan", "Budi", "R101", 900, 1000, 3, 2}));
    insertLastChild(LC, alokasiChild({"S2", "Basis Data", "Citra", "R102", 930, 1100, 4, 2}));
    insertLastChild(LC, alokasiChild({"S3", "Keamanan Siber", "Dedi", "R103", 1100, 1200, 2, 2}));
    insertLastChild(LC, alokasiChild({"S4", "Cloud Computing", "Eka", "R104", 1300, 1400, 5, 3}));

    Peserta data[5] = {
        {"103", "Caca", "Telkom University", false},
        {"102", "Bima", "ITS", false},
        {"105", "Eko", "Unair", false},
        {"101", "Ana", "Telkom University", false},
        {"104", "Dina", "ITS", false}
    };

    for (int i = 0; i < 5; i++) {
        elmParent *P = alokasiParent(data[i]);
        insertFirstParent(LP, P);
        insertNode(root, alokasiNode(P));
    }

    string relasi[6][2] = {
        {"101", "S1"}, {"101", "S3"}, {"102", "S1"},
        {"103", "S1"}, {"103", "S3"}, {"104", "S2"}
    };

    for (int i = 0; i < 6; i++) {
        elmParent *P = findParent(LP, relasi[i][0]);
        elmChild *C = findChild(LC, relasi[i][1]);
        if (P != NULL && C != NULL && !isBerelasi(P, C))
            insertLastRelasi(P, alokasiRelasi(C));
    }
}

// I.S. program dijalankan. F.S. sistem seminar berjalan sampai pengguna memilih keluar.
int main() {
    ListParent LP;
    ListChild LC;
    adrNode root;

    createListParent(LP);
    createListChild(LC);
    createTree(root);
    isiDataDummy(LP, LC, root);

    int menu = -1;
    while (menu != 0 && cin) {
        cout << "\n========== SISTEM PENDAFTARAN SEMINAR ==========\n"
             << "1. Tambah peserta       2. Tambah sesi\n"
             << "3. Daftar ke sesi       4. Batalkan daftar/antrean\n"
             << "5. Hapus peserta        6. Hapus sesi\n"
             << "7. Cari/cek relasi      8. Tampil peserta dan sesi\n"
             << "9. Tampil sesi dan peserta\n"
             << "10. Check-in peserta    11. Informasi BST\n"
             << "12. Laporan sesi        13. Tampil waiting list\n"
             << "14. Statistik kehadiran per instansi\n"
             << "0. Keluar\n"
             << "================================================\n";

        menu = bacaAngka("Pilih menu");

        if (menu == 1) {
            tambahPeserta(LP, root);
        } else if (menu == 2) {
            tambahSesi(LC);
        } else if (menu == 3 || menu == 4 || menu == 7) {
            string nim = bacaTeks("NIM");
            string kode = bacaTeks("Kode sesi");
            elmParent *P = findParent(LP, nim);
            elmChild *C = findChild(LC, kode);

            if (P == NULL || C == NULL) {
                cout << "Peserta/sesi tidak ditemukan." << endl;
            } else if (menu == 3) {
                daftarPesertaKeSesi(LP, P, C);
            } else if (menu == 4) {
                if (isBerelasi(P, C)) {
                    deleteRelasiTertentu(P, C);
                    cout << "Pendaftaran dibatalkan." << endl;
                    prosesWaitingListOtomatis(LP, C);
                } else if (isInWaitingList(C->waitingList, nim)) {
                    deleteFromWaitingList(C->waitingList, nim);
                    cout << "Peserta dikeluarkan dari waiting list." << endl;
                } else {
                    cout << "Peserta tidak terdaftar dan tidak berada di waiting list." << endl;
                }
            } else {
                cout << P->info.nama
                     << (isBerelasi(P, C) ? " terdaftar di " : " tidak terdaftar di ")
                     << C->info.judul << endl;
                cout << "Jumlah sesi peserta: " << countChildOfParent(P)
                     << ", peserta sesi: " << countParentOfChild(LP, C)
                     << ", antrean: " << countWaitingList(C->waitingList) << endl;
            }
        } else if (menu == 5) {
            elmParent *P = findParent(LP, bacaTeks("NIM"));
            if (P != NULL) {
                string nim = P->info.nim;
                deleteNode(root, nim);
                deleteParent(LP, LC, P);
                cout << "Peserta dihapus. Waiting list pada sesi terkait telah diperbarui." << endl;
            } else {
                cout << "Peserta tidak ditemukan." << endl;
            }
        } else if (menu == 6) {
            elmChild *C = findChild(LC, bacaTeks("Kode sesi"));
            if (C != NULL) {
                deleteChild(LP, LC, C);
                cout << "Sesi dan waiting list-nya dihapus." << endl;
            } else {
                cout << "Sesi tidak ditemukan." << endl;
            }
        } else if (menu == 8) {
            showAllParentWithChild(LP);
        } else if (menu == 9) {
            showAllChildWithParent(LP, LC);
        } else if (menu == 10) {
            checkInPesertaBST(root, bacaTeks("NIM"));
        } else if (menu == 11) {
            if (root == NULL) {
                cout << "Tree kosong." << endl;
            } else {
                cout << "In-order  : ";
                printInOrder(root);
                cout << "\nPre-order : ";
                printPreOrder(root);
                cout << "\nPost-order: ";
                printPostOrder(root);
                cout << "\nMin: " << findMin(root)->nim
                     << ", Max: " << findMax(root)->nim
                     << ", Tinggi: " << getHeight(root)
                     << ", Node: " << countNode(root) << endl;
            }
        } else if (menu == 12) {
            cout << "\nSesi terpopuler:" << endl;
            showSesiTerpopuler(LP, LC);
            cout << "\nSesi di bawah kuota minimal:" << endl;
            showSesiKurangKuota(LP, LC);
        } else if (menu == 13) {
            showWaitingListSesi(LC);
        } else if (menu == 14) {
            showStatistikKehadiranInstansi(LP);
        } else if (menu != 0 && menu != -1) {
            cout << "Menu tidak tersedia." << endl;
        }
    }

    return 0;
}
