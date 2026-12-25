#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

struct Peserta {
    string nim, nama, instansi;
    bool isHadir;
};

struct Sesi {
    string kode, judul, pembicara, ruang;
    int jamMulai, jamSelesai, kuota, kuotaMinimal;
};

// Queue waiting list untuk setiap sesi (FIFO).
struct nodeWait {
    string nim;
    nodeWait *next;
};

struct QueueWait {
    nodeWait *head;
    nodeWait *tail;
};

struct elmChild;
struct elmRelasi;

struct elmChild {
    Sesi info;
    QueueWait waitingList;
    elmChild *next;
};

struct elmRelasi {
    elmChild *child;
    elmRelasi *next;
};

struct elmParent {
    Peserta info;
    elmRelasi *firstRelasi;
    elmParent *next;
};

struct ListParent { elmParent *first; };
struct ListChild { elmChild *first; };

// Inisialisasi dan alokasi.
// I.S. sembarang. F.S. list/queue kosong.
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
void createWaitingList(QueueWait &Q);
elmParent* alokasiParent(Peserta x);
elmChild* alokasiChild(Sesi x);
elmRelasi* alokasiRelasi(elmChild *C);

// Insert.
// I.S. list terdefinisi dan elemen baru tersedia.
// F.S. elemen masuk pada posisi yang ditentukan.
void insertFirstParent(ListParent &LP, elmParent *P);
void insertLastChild(ListChild &LC, elmChild *C);
void insertLastRelasi(elmParent *P, elmRelasi *R);

// Operasi waiting list.
// I.S. Q terdefinisi.
// F.S. elemen NIM ditambahkan di belakang antrean jika belum ada.
void enqueueWaitingList(QueueWait &Q, string nim);
// I.S. Q terdefinisi.
// F.S. NIM paling depan dihapus dan dikembalikan; string kosong jika Q kosong.
string dequeueWaitingList(QueueWait &Q);
bool isInWaitingList(QueueWait Q, string nim);
int countWaitingList(QueueWait Q);
void deleteFromWaitingList(QueueWait &Q, string nim);
void clearWaitingList(QueueWait &Q);
void hapusPesertaDariWaitingList(ListChild LC, string nim);
void showWaitingListSesi(ListChild LC);

// Search dan pengecekan relasi.
elmParent* findParent(ListParent LP, string nim);
elmChild* findChild(ListChild LC, string kode);
bool isBerelasi(elmParent *P, elmChild *C);
int countChildOfParent(elmParent *P);
int countParentOfChild(ListParent LP, elmChild *C);

// Delete.
// I.S. elemen terkait berada di dalam list.
// F.S. relasi/elemen yang diminta dihapus dan memori dibebaskan.
void deleteRelasiTertentu(elmParent *P, elmChild *C);
void deleteAllRelasiParent(elmParent *P);
void deleteParent(ListParent &LP, ListChild &LC, elmParent *P);
void deleteChild(ListParent &LP, ListChild &LC, elmChild *C);

// Tampilan dan perhitungan.
void showSesiPeserta(elmParent *P);
void showAllParentWithChild(ListParent LP);
void showAllChildWithParent(ListParent LP, ListChild LC);
void showStatistikKehadiranInstansi(ListParent LP);

// Fitur khusus Topik 7.
bool isJadwalBentrok(elmParent *P, elmChild *C);
void daftarPesertaKeSesi(ListParent LP, elmParent *P, elmChild *C);
void prosesWaitingListOtomatis(ListParent LP, elmChild *C);
void showSesiTerpopuler(ListParent LP, ListChild LC);
void showSesiKurangKuota(ListParent LP, ListChild LC);

#endif
