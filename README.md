# Topik 7 - Pendaftaran Sesi Seminar (MLL-01)

Versi ini menambahkan dua fitur opsional ke program awal:

1. **Waiting List per sesi** menggunakan Queue FIFO.
2. **Statistik kehadiran per instansi** berdasarkan status check-in peserta.

## Isi folder

- `Mll.h` dan `Mll.cpp`: ADT Multi Linked-List, relasi, waiting list, laporan, dan statistik instansi.
- `Bst.h` dan `Bst.cpp`: ADT Binary Search Tree berdasarkan NIM, termasuk check-in.
- `Main.cpp`: menu utama dan integrasi BST dengan MLL.

## Kompilasi

Dari folder ini, jalankan:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic Main.cpp Mll.cpp Bst.cpp -o seminar_mll01
```

Jalankan program:

```bash
./seminar_mll01
```

## Cara kerja Waiting List

- Setiap node sesi (`elmChild`) mempunyai `QueueWait` sendiri.
- Jika peserta mendaftar ketika kuota sesi penuh, NIM peserta dimasukkan ke belakang antrean.
- Urutan antrean menggunakan FIFO (First In, First Out).
- Ketika pendaftaran dibatalkan atau peserta dihapus, kursi kosong ditawarkan otomatis kepada peserta paling depan pada waiting list.
- Saat antrean diproses, peserta yang sudah tidak ada, sudah terdaftar, atau jadwalnya bertabrakan akan dilewati.
- Peserta dapat membatalkan pendaftaran maupun membatalkan posisi antreannya melalui menu 4.
- Menu 13 menampilkan waiting list untuk setiap sesi.

## Cara kerja statistik instansi

Menu 14 mengelompokkan peserta berdasarkan nama instansi, lalu menampilkan:

- Total peserta pada instansi tersebut.
- Jumlah peserta yang sudah check-in.
- Jumlah peserta yang belum check-in.

Rekap dihitung langsung dengan menelusuri linked-list peserta. Program tidak menggunakan `map`, `vector`, atau struktur penyimpanan tambahan.

## Data uji

Program masih memuat data dummy seperti versi awal. Sesi S1 mempunyai kuota 3 dan sudah berisi 3 peserta. Karena itu, NIM `105` dapat digunakan untuk mencoba waiting list:

1. Pilih menu `3`.
2. Masukkan NIM `105` dan kode sesi `S1`.
3. Peserta akan masuk waiting list karena kuota penuh.
4. Pilih menu `4`, masukkan NIM `102` dan kode sesi `S1` untuk membatalkan pendaftaran.
5. Sistem otomatis mempromosikan NIM `105` dari waiting list ke daftar peserta sesi S1.

Untuk mencoba statistik, pilih menu `10`, lakukan check-in dengan NIM `101`, lalu pilih menu `14`.

## Catatan implementasi

- Waktu sesi tetap menggunakan format angka HHMM seperti pada program awal.
- Statistik kehadiran dihitung per peserta, bukan per jumlah sesi yang diikuti.
- Waiting list merupakan fitur tambahan; fitur wajib BST dan MLL tetap dipertahankan.
