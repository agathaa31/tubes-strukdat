#include "Mll.h"

// I.S. sembarang. F.S. list parent/list child/queue dalam keadaan kosong.
void createListParent(ListParent &LP) { LP.first = NULL; }
// I.S. sembarang. F.S. list child kosong.
void createListChild(ListChild &LC) { LC.first = NULL; }
// I.S. sembarang. F.S. queue waiting list kosong.
void createWaitingList(QueueWait &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

// I.S. data x terdefinisi. F.S. alamat elemen baru dikembalikan.
elmParent* alokasiParent(Peserta x) {
    return new elmParent{x, NULL, NULL};
}

// I.S. data sesi x terdefinisi. F.S. alamat elemen child baru dikembalikan.
elmChild* alokasiChild(Sesi x) {
    elmChild *C = new elmChild;
    C->info = x;
    createWaitingList(C->waitingList);
    C->next = NULL;
    return C;
}

// I.S. C merupakan elemen child yang valid. F.S. alamat relasi baru dikembalikan.
elmRelasi* alokasiRelasi(elmChild *C) {
    return new elmRelasi{C, NULL};
}

// I.S. list terdefinisi dan P/C/R merupakan elemen baru.
// F.S. P menjadi parent pertama, sedangkan C/R ditambahkan di akhir list.
void insertFirstParent(ListParent &LP, elmParent *P) {
    P->next = LP.first;
    LP.first = P;
}

// I.S. LC terdefinisi dan C merupakan child baru. F.S. C menjadi elemen terakhir.
void insertLastChild(ListChild &LC, elmChild *C) {
    C->next = NULL;
    if (LC.first == NULL) {
        LC.first = C;
    } else {
        elmChild *Q = LC.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
}

// I.S. P terdefinisi dan R merupakan relasi baru. F.S. R menjadi relasi terakhir P.
void insertLastRelasi(elmParent *P, elmRelasi *R) {
    R->next = NULL;
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        elmRelasi *Q = P->firstRelasi;
        while (Q->next != NULL) Q = Q->next;
        Q->next = R;
    }
}

// I.S. Q terdefinisi dan nim merupakan NIM peserta.
// F.S. mengembalikan true jika NIM ditemukan di dalam queue.
bool isInWaitingList(QueueWait Q, string nim) {
    nodeWait *W = Q.head;
    bool ditemukan = false;
    while (W != NULL && !ditemukan) {
        if (W->nim == nim) ditemukan = true;
        else W = W->next;
    }
    return ditemukan;
}

// I.S. Q terdefinisi dan nim merupakan NIM peserta. F.S. nim ditambahkan di belakang jika belum ada.
void enqueueWaitingList(QueueWait &Q, string nim) {
    if (!isInWaitingList(Q, nim)) {
        nodeWait *W = new nodeWait{nim, NULL};
        if (Q.head == NULL) {
            Q.head = W;
            Q.tail = W;
        } else {
            Q.tail->next = W;
            Q.tail = W;
        }
    }
}

// I.S. Q terdefinisi.
// F.S. NIM paling depan dihapus dan dikembalikan; hasil kosong jika antrean kosong.
string dequeueWaitingList(QueueWait &Q) {
    string nim = "";
    if (Q.head != NULL) {
        nodeWait *hapus = Q.head;
        nim = hapus->nim;
        Q.head = hapus->next;
        if (Q.head == NULL) Q.tail = NULL;
        delete hapus;
    }
    return nim;
}

// I.S. Q terdefinisi. F.S. jumlah node dalam waiting list dikembalikan.
int countWaitingList(QueueWait Q) {
    int jumlah = 0;
    nodeWait *W = Q.head;
    while (W != NULL) {
        jumlah++;
        W = W->next;
    }
    return jumlah;
}

// I.S. Q terdefinisi.
// F.S. seluruh node dengan NIM yang diminta dihapus dari queue.
void deleteFromWaitingList(QueueWait &Q, string nim) {
    nodeWait *W = Q.head;
    nodeWait *prec = NULL;
    while (W != NULL) {
        if (W->nim == nim) {
            nodeWait *hapus = W;
            if (prec == NULL) Q.head = W->next;
            else prec->next = W->next;
            if (Q.tail == W) Q.tail = prec;
            W = W->next;
            delete hapus;
        } else {
            prec = W;
            W = W->next;
        }
    }
}

// I.S. Q terdefinisi. F.S. seluruh node queue dihapus dan head/tail menjadi NULL.
void clearWaitingList(QueueWait &Q) {
    while (Q.head != NULL) dequeueWaitingList(Q);
}

// I.S. LC terdefinisi dan nim merupakan NIM peserta yang akan dihapus.
// F.S. NIM tersebut tidak lagi berada pada waiting list sesi mana pun.
void hapusPesertaDariWaitingList(ListChild LC, string nim) {
    for (elmChild *C = LC.first; C != NULL; C = C->next)
        deleteFromWaitingList(C->waitingList, nim);
}

// I.S. list child terdefinisi.
// F.S. isi waiting list setiap sesi ditampilkan.
void showWaitingListSesi(ListChild LC) {
    if (LC.first == NULL) cout << "Belum ada sesi." << endl;
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        cout << "\n" << C->info.kode << " - " << C->info.judul
             << " | Antrean: " << countWaitingList(C->waitingList) << " peserta" << endl;
        if (C->waitingList.head == NULL) {
            cout << "   (Waiting list kosong)" << endl;
        } else {
            int nomor = 1;
            nodeWait *W = C->waitingList.head;
            while (W != NULL) {
                cout << "   " << nomor << ". NIM " << W->nim << endl;
                nomor++;
                W = W->next;
            }
        }
    }
}

// I.S. list terdefinisi.
// F.S. alamat parent/child yang memiliki key terkait dikembalikan, atau NULL.
elmParent* findParent(ListParent LP, string nim) {
    elmParent *P = LP.first;
    while (P != NULL && P->info.nim != nim) P = P->next;
    return P;
}

// I.S. LC terdefinisi dan kode merupakan kode sesi yang dicari.
// F.S. alamat sesi ditemukan dikembalikan, atau NULL jika tidak ada.
elmChild* findChild(ListChild LC, string kode) {
    elmChild *C = LC.first;
    while (C != NULL && C->info.kode != kode) C = C->next;
    return C;
}

// I.S. P dan C merupakan elemen yang valid.
// F.S. true dikembalikan jika P memiliki relasi menuju C.
bool isBerelasi(elmParent *P, elmChild *C) {
    bool ditemukan = false;
    elmRelasi *R = P->firstRelasi;
    while (R != NULL && !ditemukan) {
        if (R->child == C) ditemukan = true;
        else R = R->next;
    }
    return ditemukan;
}

// I.S. P merupakan parent yang valid.
// F.S. jumlah sesi yang diikuti P dikembalikan.
int countChildOfParent(elmParent *P) {
    int n = 0;
    for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next) n++;
    return n;
}

// I.S. LP dan C terdefinisi.
// F.S. jumlah peserta yang terhubung dengan C dikembalikan.
int countParentOfChild(ListParent LP, elmChild *C) {
    int n = 0;
    for (elmParent *P = LP.first; P != NULL; P = P->next)
        if (isBerelasi(P, C)) n++;
    return n;
}

// I.S. P memiliki kemungkinan relasi menuju C.
// F.S. relasi P-C dihapus jika ditemukan.
void deleteRelasiTertentu(elmParent *P, elmChild *C) {
    elmRelasi *R = P->firstRelasi;
    elmRelasi *prec = NULL;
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

// I.S. P terdefinisi. F.S. seluruh node relasi milik P dihapus.
void deleteAllRelasiParent(elmParent *P) {
    while (P->firstRelasi != NULL)
        deleteRelasiTertentu(P, P->firstRelasi->child);
}

// I.S. P berada di LP.
// F.S. P, seluruh relasinya, dan semua antrean P dibersihkan; kursi kosong
//      pada sesi lain langsung ditawarkan kepada waiting list.
void deleteParent(ListParent &LP, ListChild &LC, elmParent *P) {
    if (P != NULL) {
        string nim = P->info.nim;
        hapusPesertaDariWaitingList(LC, nim);
        deleteAllRelasiParent(P);

        if (LP.first == P) {
            LP.first = P->next;
        } else {
            elmParent *Q = LP.first;
            while (Q != NULL && Q->next != P) Q = Q->next;
            if (Q != NULL) Q->next = P->next;
        }
        delete P;

        for (elmChild *C = LC.first; C != NULL; C = C->next)
            prosesWaitingListOtomatis(LP, C);
    }
}

// I.S. C berada di LC.
// F.S. seluruh relasi menuju C dan waiting list C dibersihkan, lalu C dihapus.
void deleteChild(ListParent &LP, ListChild &LC, elmChild *C) {
    if (C != NULL) {
        for (elmParent *P = LP.first; P != NULL; P = P->next)
            deleteRelasiTertentu(P, C);

        clearWaitingList(C->waitingList);
        if (LC.first == C) {
            LC.first = C->next;
        } else {
            elmChild *Q = LC.first;
            while (Q != NULL && Q->next != C) Q = Q->next;
            if (Q != NULL) Q->next = C->next;
        }
        delete C;
    }
}

// I.S. P terdefinisi. F.S. data peserta dan seluruh sesi yang diikutinya ditampilkan.
void showSesiPeserta(elmParent *P) {
    if (P != NULL) {
        cout << P->info.nim << " | " << P->info.nama << " | " << P->info.instansi
             << " | " << (P->info.isHadir ? "Hadir" : "Belum hadir")
             << " | " << countChildOfParent(P) << " sesi" << endl;
        for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next) {
            Sesi s = R->child->info;
            cout << "   - " << s.kode << " " << s.judul << " (" << s.jamMulai << "-"
                 << s.jamSelesai << ", " << s.ruang << ", " << s.pembicara << ")" << endl;
        }
    }
}

// I.S. LP terdefinisi. F.S. seluruh peserta dan sesi yang diikutinya ditampilkan.
void showAllParentWithChild(ListParent LP) {
    if (LP.first == NULL) cout << "Belum ada peserta." << endl;
    for (elmParent *P = LP.first; P != NULL; P = P->next) showSesiPeserta(P);
}

// I.S. LP dan LC terdefinisi. F.S. seluruh sesi dan peserta pendaftarnya ditampilkan.
void showAllChildWithParent(ListParent LP, ListChild LC) {
    if (LC.first == NULL) cout << "Belum ada sesi." << endl;
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        cout << C->info.kode << " | " << C->info.judul << " | " << C->info.jamMulai << "-"
             << C->info.jamSelesai << " | " << countParentOfChild(LP, C) << "/"
             << C->info.kuota << " peserta | Waiting list: "
             << countWaitingList(C->waitingList) << endl;
        for (elmParent *P = LP.first; P != NULL; P = P->next)
            if (isBerelasi(P, C)) cout << "   - " << P->info.nim << " " << P->info.nama << endl;
    }
}

// I.S. data peserta pada LP terdefinisi.
// F.S. rekap jumlah peserta dan peserta hadir ditampilkan per instansi.
// Rekap dihitung langsung dari linked-list, tanpa array/map tambahan.
void showStatistikKehadiranInstansi(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Belum ada data peserta." << endl;
    } else {
        cout << "\nSTATISTIK KEHADIRAN PER INSTANSI" << endl;
        cout << "-----------------------------------------------" << endl;
        cout << "Instansi | Total Peserta | Hadir | Belum Hadir" << endl;
        cout << "-----------------------------------------------" << endl;

        for (elmParent *P = LP.first; P != NULL; P = P->next) {
            bool sudahDitampilkan = false;
            elmParent *Q = LP.first;

            // Cek apakah instansi yang sama sudah dicetak pada node sebelumnya.
            while (Q != P && !sudahDitampilkan) {
                if (Q->info.instansi == P->info.instansi)
                    sudahDitampilkan = true;
                else
                    Q = Q->next;
            }

            if (!sudahDitampilkan) {
                int totalDaftar = 0;
                int totalHadir = 0;
                for (elmParent *R = LP.first; R != NULL; R = R->next) {
                    if (R->info.instansi == P->info.instansi) {
                        totalDaftar++;
                        if (R->info.isHadir) totalHadir++;
                    }
                }
                int belumHadir = totalDaftar - totalHadir;
                string namaInstansi = P->info.instansi;
                if (namaInstansi == "") namaInstansi = "(Belum diisi)";
                cout << namaInstansi << " | " << totalDaftar << " | "
                     << totalHadir << " | " << belumHadir << endl;
            }
        }
        cout << "-----------------------------------------------" << endl;
    }
}

// I.S. P memiliki daftar sesi dan C adalah sesi yang akan diperiksa.
// F.S. true jika waktu C bertabrakan dengan salah satu sesi P.
bool isJadwalBentrok(elmParent *P, elmChild *C) {
    bool bentrok = false;
    for (elmRelasi *R = P->firstRelasi; R != NULL; R = R->next) {
        if (C->info.jamMulai < R->child->info.jamSelesai &&
            R->child->info.jamMulai < C->info.jamSelesai)
            bentrok = true;
    }
    return bentrok;
}

// I.S. P dan C valid; LP terdefinisi.
// F.S. P terdaftar, masuk waiting list, atau ditolak sesuai syarat.
void daftarPesertaKeSesi(ListParent LP, elmParent *P, elmChild *C) {
    if (P == NULL || C == NULL) {
        cout << "Data peserta/sesi tidak valid." << endl;
    } else {
        // Dahulukan antrean lama apabila saat ini tersedia kursi.
        prosesWaitingListOtomatis(LP, C);

        if (isBerelasi(P, C)) {
            cout << "Peserta sudah terdaftar." << endl;
        } else if (isInWaitingList(C->waitingList, P->info.nim)) {
            cout << "Peserta sudah berada di waiting list." << endl;
        } else if (isJadwalBentrok(P, C)) {
            cout << "Jadwal bentrok. Peserta tidak dapat mendaftar/masuk waiting list." << endl;
        } else if (countParentOfChild(LP, C) >= C->info.kuota) {
            enqueueWaitingList(C->waitingList, P->info.nim);
            cout << "Kuota penuh. Peserta masuk waiting list urutan "
                 << countWaitingList(C->waitingList) << "." << endl;
        } else {
            insertLastRelasi(P, alokasiRelasi(C));
            cout << "Pendaftaran berhasil." << endl;
        }
    }
}

// I.S. C terdefinisi dan dapat memiliki antrean waiting list.
// F.S. Selama kursi tersedia, peserta antrean diproses berurutan (FIFO).
//      Peserta yang tidak lagi valid dilewati dan dikeluarkan dari antrean.
void prosesWaitingListOtomatis(ListParent LP, elmChild *C) {
    if (C != NULL) {
        while (C->waitingList.head != NULL &&
               countParentOfChild(LP, C) < C->info.kuota) {
            string nim = dequeueWaitingList(C->waitingList);
            elmParent *P = findParent(LP, nim);

            if (P == NULL) {
                cout << "Waiting list NIM " << nim
                     << " dilewati: peserta tidak ditemukan." << endl;
            } else if (isBerelasi(P, C)) {
                cout << "Waiting list NIM " << nim
                     << " dilewati: peserta sudah terdaftar." << endl;
            } else if (isJadwalBentrok(P, C)) {
                cout << "Waiting list NIM " << nim
                     << " dilewati: jadwal sudah bentrok." << endl;
            } else {
                insertLastRelasi(P, alokasiRelasi(C));
                cout << "Waiting list diproses: NIM " << nim
                     << " berhasil didaftarkan ke " << C->info.kode << "." << endl;
            }
        }
    }
}

// I.S. LP dan LC terdefinisi. F.S. sesi dengan pendaftar terbanyak ditampilkan.
void showSesiTerpopuler(ListParent LP, ListChild LC) {
    int maks = 0;
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        int jumlah = countParentOfChild(LP, C);
        if (jumlah > maks) maks = jumlah;
    }

    if (maks == 0) {
        cout << "Belum ada pendaftaran." << endl;
    } else {
        for (elmChild *C = LC.first; C != NULL; C = C->next) {
            if (countParentOfChild(LP, C) == maks)
                cout << C->info.kode << " " << C->info.judul
                     << " : " << maks << " peserta" << endl;
        }
    }
}

// I.S. LP dan LC terdefinisi. F.S. sesi di bawah kuota minimal ditampilkan.
void showSesiKurangKuota(ListParent LP, ListChild LC) {
    bool ada = false;
    for (elmChild *C = LC.first; C != NULL; C = C->next) {
        int n = countParentOfChild(LP, C);
        if (n < C->info.kuotaMinimal) {
            ada = true;
            cout << C->info.kode << " " << C->info.judul << " : " << n
                 << " dari minimal " << C->info.kuotaMinimal << endl;
        }
    }
    if (!ada) cout << "Semua sesi sudah memenuhi kuota minimal." << endl;
}
