#ifndef MLL_H
#define MLL_H
#include <iostream>
#include <string>
using namespace std;

struct Peserta { string nim, nama, instansi; bool isHadir; };
struct Sesi { string kode, judul, pembicara, ruang; int jamMulai, jamSelesai, kuota, kuotaMinimal; };
struct elmChild { Sesi info; elmChild *next; };
struct elmRelasi { elmChild *child; elmRelasi *next; };
struct elmParent { Peserta info; elmRelasi *firstRelasi; elmParent *next; };
struct ListParent { elmParent *first; };
struct ListChild { elmChild *first; };

// I.S. sembarang. F.S. list kosong
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
// Mengembalikan elemen baru berisi data x
elmParent* alokasiParent(Peserta x);
elmChild* alokasiChild(Sesi x);
elmRelasi* alokasiRelasi(elmChild *C);
// I.S. list terdefinisi. F.S. P menjadi elemen pertama
void insertFirstParent(ListParent &LP, elmParent *P);
// I.S. list terdefinisi. F.S. C menjadi elemen terakhir
void insertLastChild(ListChild &LC, elmChild *C);
// I.S. P ada. F.S. R menjadi relasi terakhir milik P
void insertLastRelasi(elmParent *P, elmRelasi *R);
// Mengembalikan alamat elemen yang dicari, atau NULL
elmParent* findParent(ListParent LP, string nim);
elmChild* findChild(ListChild LC, string kode);
bool isBerelasi(elmParent *P, elmChild *C);
int countChildOfParent(elmParent *P);
int countParentOfChild(ListParent LP, elmChild *C);
// I.S. sembarang. F.S. relasi P ke C terhapus jika ada
void deleteRelasiTertentu(elmParent *P, elmChild *C);
// I.S. P ada. F.S. semua relasi P terhapus
void deleteAllRelasiParent(elmParent *P);
// I.S. P/C ada di list. F.S. elemen beserta relasinya terhapus
void deleteParent(ListParent &LP, elmParent *P);
void deleteChild(ListParent &LP, ListChild &LC, elmChild *C);
// I.S. data terdefinisi. F.S. data tampil di layar
void showSesiPeserta(elmParent *P);
void showAllParentWithChild(ListParent LP);
void showAllChildWithParent(ListParent LP, ListChild LC);
bool isJadwalBentrok(elmParent *P, elmChild *C);
// I.S. P dan C ada. F.S. relasi bertambah jika syarat terpenuhi
void daftarPesertaKeSesi(ListParent LP, elmParent *P, elmChild *C);
// I.S. list terdefinisi. F.S. laporan tampil di layar
void showSesiTerpopuler(ListParent LP, ListChild LC);
void showSesiKurangKuota(ListParent LP, ListChild LC);
#endif
