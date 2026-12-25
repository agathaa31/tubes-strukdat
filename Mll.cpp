#include "Mll.h"

void createListParent(ListParent &LP) { LP.first = NULL; }
void createListChild(ListChild &LC) { LC.first = NULL; }
elmParent* alokasiParent(Peserta x) { return new elmParent{x, NULL, NULL}; }
elmChild* alokasiChild(Sesi x) { return new elmChild{x, NULL}; }
elmRelasi* alokasiRelasi(elmChild *C) { return new elmRelasi{C, NULL}; }

void insertFirstParent(ListParent &LP, elmParent *P) {
    P->next = LP.first;
    LP.first = P;
}
void insertLastChild(ListChild &LC, elmChild *C) {
    if (LC.first == NULL) LC.first = C;
    else {
        elmChild *Q = LC.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
}
void insertLastRelasi(elmParent *P, elmRelasi *R) {
    if (P->firstRelasi == NULL) P->firstRelasi = R;
    else {
        elmRelasi *Q = P->firstRelasi;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;
    }
}
elmParent* findParent(ListParent LP, string nim) {
    elmParent *P = LP.first;
    while (P != NULL && P->info.nim != nim) P = P->next;
    return P;
}
elmChild* findChild(ListChild LC, string kode) {
    elmChild *C = LC.first;
    while (C != NULL && C->info.kode != kode) C = C->next;
    return C;
}
bool isBerelasi(elmParent *P, elmChild *C) {
    elmRelasi *R = P->firstRelasi;
    while (R != NULL && R->child != C) R = R->next;
    return R != NULL;
}
int countChildOfParent(elmParent *P) {
    int n = 0;
    for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next) n++;
    return n;
}
int countParentOfChild(ListParent LP, elmChild *C) {
    int n = 0;
    for (elmParent *P = LP.first; P != NULL; P = P->next)
        if (isBerelasi(P, C)) n++;
    return n;
}
void deleteRelasiTertentu(elmParent *P, elmChild *C) {
    elmRelasi *R = P->firstRelasi, *prec = NULL;
    while (R != NULL && R->child != C) {
        prec = R;
        R = R->next;
    }
    if (R != NULL) {
        if (prec == NULL) P->firstRelasi = R->next;
        else prec->next = R->next;
        delete R;
    }
}
void deleteAllRelasiParent(elmParent *P) {
    while (P->firstRelasi != NULL) deleteRelasiTertentu(P, P->firstRelasi->child);
}
void deleteParent(ListParent &LP, elmParent *P) {
    deleteAllRelasiParent(P);
    if (LP.first == P) LP.first = P->next;
    else {
        elmParent *Q = LP.first;
        while (Q->next != P) Q = Q->next;
        Q->next = P->next;
    }
    delete P;
}
void deleteChild(ListParent &LP, ListChild &LC, elmChild *C) {
    for (elmParent *P = LP.first; P != NULL; P = P->next) deleteRelasiTertentu(P, C);
    if (LC.first == C) LC.first = C->next;
    else {
        elmChild *Q = LC.first;
        while (Q->next != C) Q = Q->next;
        Q->next = C->next;
    }
    delete C;
}
void showSesiPeserta(elmParent *P) {
    cout << P->info.nim << " | " << P->info.nama << " | " << P->info.instansi
         << " | " << (P->info.isHadir ? "Hadir" : "Belum hadir")
         << " | " << countChildOfParent(P) << " sesi" << endl;
    for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next) {
        Sesi s = R->child->info;
        cout << "   - " << s.kode << " " << s.judul << " (" << s.jamMulai << "-"
             << s.jamSelesai << ", " << s.ruang << ", " << s.pembicara << ")" << endl;
    }
}
void showAllParentWithChild(ListParent LP) {
    if (LP.first == NULL) cout << "Belum ada peserta." << endl;
    for (elmParent *P = LP.first; P != NULL; P = P->next) showSesiPeserta(P);
}
void showAllChildWithParent(ListParent LP, ListChild LC) {
    if (LC.first == NULL) cout << "Belum ada sesi." << endl;
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        cout << C->info.kode << " | " << C->info.judul << " | " << C->info.jamMulai << "-"
             << C->info.jamSelesai << " | " << countParentOfChild(LP, C) << "/"
             << C->info.kuota << " peserta" << endl;
        for (elmParent *P = LP.first; P != NULL; P = P->next)
            if (isBerelasi(P, C)) cout << "   - " << P->info.nim << " " << P->info.nama << endl;
    }
}
bool isJadwalBentrok(elmParent *P, elmChild *C) {
    bool bentrok = false;
    for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next)
        if (C->info.jamMulai < R->child->info.jamSelesai && R->child->info.jamMulai < C->info.jamSelesai)
            bentrok = true;
    return bentrok;
}
void daftarPesertaKeSesi(ListParent LP, elmParent *P, elmChild *C) {
    if (isBerelasi(P, C)) cout << "Peserta sudah terdaftar." << endl;
    else if (countParentOfChild(LP, C) >= C->info.kuota) cout << "Kuota penuh." << endl;
    else if (isJadwalBentrok(P, C)) cout << "Jadwal bentrok." << endl;
    else {
        insertLastRelasi(P, alokasiRelasi(C));
        cout << "Pendaftaran berhasil." << endl;
    }
}
void showSesiTerpopuler(ListParent LP, ListChild LC) {
    int maks = 0;
    for (elmChild *C = LC.first; C != NULL; C = C->next)
        if (countParentOfChild(LP, C) > maks) maks = countParentOfChild(LP, C);
    if (maks == 0) cout << "Belum ada pendaftaran." << endl;
    else
        for (elmChild *C = LC.first; C != NULL; C = C->next)
            if (countParentOfChild(LP, C) == maks)
                cout << C->info.kode << " " << C->info.judul << " : " << maks << " peserta" << endl;
}
void showSesiKurangKuota(ListParent LP, ListChild LC) {
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        int n = countParentOfChild(LP, C);
        if (n < C->info.kuotaMinimal)
            cout << C->info.kode << " " << C->info.judul << " : " << n
                 << " dari minimal " << C->info.kuotaMinimal << endl;
    }
}
