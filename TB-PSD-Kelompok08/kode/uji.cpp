// uji.cpp - Pengujian Otomatis Lengkap F1 hingga F8 + Fitur Berkas <fstream> (24 Kasus Uji)
#include <iostream>
#include <cstdio>
#include "sipus.h"

using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

int main() {
    DaftarBuku db;
    DaftarAnggota da;
    DaftarTransaksi dt;

    inisialisasi(db, KAPASITAS_AWAL);
    inisialisasi(da, KAPASITAS_AWAL);
    inisialisasi(dt, KAPASITAS_AWAL);

    // ========================================================================
    // PENGUJIAN F1: KELOLA BUKU & ARRAY DINAMIS
    // ========================================================================
    cek(tambahBuku(db, {"BK-003", "Basis Data Relasional", "Abdul Kadir", 1, 2021, 2, 0}),
        "Uji 01 (F1): Tambah buku BK-003 valid");
    cek(!tambahBuku(db, {"B-001", "Kode Salah", "Anonim", 0, 2022, 1, 0}),
        "Uji 02 (F1): Tolak format kode buku salah");
    cek(!tambahBuku(db, {"BK-003", "Duplikat", "Penulis", 0, 2022, 1, 0}),
        "Uji 03 (F1): Tolak kode buku ganda BK-003");

    tambahBuku(db, {"BK-001", "Algoritma & Pemrograman", "Rinaldi Munir", 0, 2022, 3, 0});
    tambahBuku(db, {"BK-005", "Matematika Diskrit", "Kenneth Rosen", 3, 2019, 1, 0});
    tambahBuku(db, {"BK-002", "Struktur Data C++", "Budi Raharjo", 0, 2023, 2, 0});
    bool bukuKeLima = tambahBuku(db, {"BK-004", "Jaringan Komputer", "Andrew Tanenbaum", 2, 2020, 0, 0});
    cek(bukuKeLima && db.n == 5 && db.kapasitas == 8,
        "Uji 04 (F1): Pembesaran otomatis array dinamis Buku (4 -> 8)");

    cek(ubahBuku(db, "BK-005", {"BK-005", "Matematika Diskrit Ed. 8", "Kenneth Rosen", 3, 2020, 2, 0}) &&
        cariKodeConst(db, "BK-005")->stok == 2,
        "Uji 05 (F1): Ubah data buku BK-005 memperbarui judul & stok");

    // ========================================================================
    // PENGUJIAN F2: KELOLA ANGGOTA & ARRAY DINAMIS
    // ========================================================================
    tambahAnggota(da, {"AG-001", "Joy Yabes", "Teknologi Informasi", 0});
    tambahAnggota(da, {"AG-002", "Noel Tavaota Raya Duha", "Teknologi Informasi", 0});
    tambahAnggota(da, {"AG-003", "Made Suryawan", "Teknik Elektro", 0});
    tambahAnggota(da, {"AG-004", "Ni Luh Putu Ayu", "Ilmu Komputer", 0});
    bool anggotaKeLima = tambahAnggota(da, {"AG-005", "I Wayan Pratama", "Teknologi Informasi", 0});
    cek(anggotaKeLima && da.n == 5 && da.kapasitas == 8,
        "Uji 06 (F2): Pembesaran otomatis array dinamis Anggota (4 -> 8)");
    cek(!tambahAnggota(da, {"AG-001", "Ganda", "TI", 0}),
        "Uji 07 (F2): Tolak ID anggota ganda AG-001");

    // ========================================================================
    // PENGUJIAN F3: PEMINJAMAN BUKU & KASUS BATAS
    // ========================================================================
    cek(pinjamBuku(dt, db, da, "AG-001", "BK-001", {1, 11, 2026}) &&
        cariKodeConst(db, "BK-001")->stok == 2 &&
        cariAnggotaConst(da, "AG-001")->sedangPinjam == 1,
        "Uji 08 (F3): Peminjaman pertama AG-001 berhasil & stok/pinjam terbarui");

    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-004", {1, 11, 2026}),
        "Uji 09 (F3): Tolak peminjaman buku dengan stok 0 (BK-004)");

    pinjamBuku(dt, db, da, "AG-001", "BK-002", {1, 11, 2026});
    pinjamBuku(dt, db, da, "AG-001", "BK-003", {2, 11, 2026});
    cek(!pinjamBuku(dt, db, da, "AG-001", "BK-005", {2, 11, 2026}),
        "Uji 10 (F3): Tolak peminjaman buku ke-4 untuk AG-001 (batas maks 3)");

    cek(!hapusBuku(db, dt, "BK-001"),
        "Uji 11 (F1/F3): Tolak penghapusan buku BK-001 yang masih dipinjam");

    // ========================================================================
    // PENGUJIAN F4: PENGEMBALIAN BUKU & PERHITUNGAN DENDA
    // ========================================================================
    // Transaksi #1: pinjam 01/11/2026, kembali 08/11/2026 (7 hari -> denda Rp0)
    cek(kembalikanBuku(dt, db, da, 1, {8, 11, 2026}) &&
        cariTransaksiConst(dt, 1)->denda == 0 &&
        cariKodeConst(db, "BK-001")->stok == 3 &&
        cariAnggotaConst(da, "AG-001")->sedangPinjam == 2,
        "Uji 12 (F4): Pengembalian tepat waktu (7 hari) bebas denda (Rp0)");

    // Transaksi #2: pinjam 01/11/2026, kembali 11/11/2026 (10 hari -> telat 3 hari -> Rp3.000)
    cek(kembalikanBuku(dt, db, da, 2, {11, 11, 2026}) &&
        cariTransaksiConst(dt, 2)->denda == 3000,
        "Uji 13 (F4): Pengembalian terlambat 3 hari dikenakan denda Rp3.000");

    cek(!kembalikanBuku(dt, db, da, 2, {12, 11, 2026}),
        "Uji 14 (F4): Tolak pengembalian ganda untuk transaksi #2 yang sudah selesai");

    // Tambah transaksi ke-4 & ke-5 untuk AG-002 pada bulan berbeda (Desember & Januari)
    pinjamBuku(dt, db, da, "AG-002", "BK-001", {5, 12, 2026});
    bool trxKeLima = pinjamBuku(dt, db, da, "AG-002", "BK-005", {10, 1, 2026});
    cek(trxKeLima && dt.n == 5 && dt.kapasitas == 8,
        "Uji 15 (F3): Pembesaran otomatis array dinamis Transaksi (4 -> 8)");

    // Kembalikan transaksi #4 terlambat 2 hari (9 hari -> Rp2.000)
    kembalikanBuku(dt, db, da, 4, {14, 12, 2026});

    // ========================================================================
    // PENGUJIAN F5: PENCARIAN BUKU & BINARY SEARCH REKURSIF
    // ========================================================================
    urutkanKode(db);
    int idxAda = binarySearchKode(db.data, 0, db.n - 1, "BK-003");
    int idxTidakAda = binarySearchKode(db.data, 0, db.n - 1, "BK-999");
    cek(idxAda == 2 && db.data[idxAda].kode == "BK-003",
        "Uji 16 (F5): Binary search rekursif menemukan BK-003 pada indeks 2");
    cek(idxTidakAda == -1,
        "Uji 17 (F5): Binary search rekursif mengembalikan -1 untuk kode BK-999");

    // ========================================================================
    // PENGUJIAN F6: PENGURUTAN MANUAL (KODE, JUDUL, TOTAL DIPINJAM)
    // ========================================================================
    urutkanJudul(db);
    // Urutan judul alfabetis: Algoritma..., Basis Data..., Jaringan..., Matematika..., Struktur...
    cek(db.data[0].kode == "BK-001" && db.data[4].kode == "BK-002",
        "Uji 18 (F6): Pengurutan manual berdasarkan judul menaik (A-Z)");

    urutkanDipinjam(db);
    // BK-001 dipinjam 2 kali (terbanyak)
    cek(db.data[0].kode == "BK-001" && db.data[0].totalDipinjam == 2,
        "Uji 19 (F6): Pengurutan manual berdasarkan jumlah dipinjam menurun (terpopuler)");

    // ========================================================================
    // PENGUJIAN F7: LAPORAN REKAP 2D KATEGORI x BULAN (5 x 12)
    // ========================================================================
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(dt, db, rekap);
    // Kategori 0 (Pemrograman): 2 di Nov (idx 10) + 1 di Des (idx 11) = 3; Kategori 1 (Basis Data): 1 di Nov; Kategori 3 (Matematika): 1 di Jan (idx 0)
    cek(rekap[0][10] == 2 && rekap[0][11] == 1 && rekap[1][10] == 1 && rekap[3][0] == 1,
        "Uji 20 (F7): Matriks 2D rekap[5][12] menghitung peminjaman per kategori & bulan akurat");

    // ========================================================================
    // PENGUJIAN F8: FUNGSI REKURSIF TOTAL DENDA & RIWAYAT ANGGOTA
    // ========================================================================
    // Total denda keseluruhan: Trx #2 (3000) + Trx #4 (2000) = 5000
    cek(totalDendaRekursif(dt.data, dt.n) == 5000,
        "Uji 21 (F8): totalDendaRekursif menghitung total denda Rp5.000 dengan benar");

    // Riwayat AG-001 = 3 transaksi (denda Rp3.000), AG-002 = 2 transaksi (denda Rp2.000)
    cek(hitungRiwayatAnggotaRekursif(dt.data, 0, dt.n, "AG-001") == 3 &&
        totalDendaAnggotaRekursif(dt.data, 0, dt.n, "AG-001") == 3000 &&
        hitungRiwayatAnggotaRekursif(dt.data, 0, dt.n, "AG-002") == 2 &&
        totalDendaAnggotaRekursif(dt.data, 0, dt.n, "AG-002") == 2000,
        "Uji 22 (F8): Rekursi riwayat & total denda per anggota (AG-001 & AG-002) akurat");

    // ========================================================================
    // PENGUJIAN FITUR TAMBAHAN 3.1a: SIMPAN & MUAT BERKAS (<fstream>)
    // ========================================================================
    const string prefixUji = "uji_temp_sipus";
    bool simpanOk = simpanSemuaData(db, da, dt, prefixUji);
    DaftarBuku dbMuat; DaftarAnggota daMuat; DaftarTransaksi dtMuat;
    inisialisasi(dbMuat, 4); inisialisasi(daMuat, 4); inisialisasi(dtMuat, 4);
    bool muatOk = muatSemuaData(dbMuat, daMuat, dtMuat, prefixUji);
    cek(simpanOk && muatOk && dbMuat.n == 5 && daMuat.n == 5 && dtMuat.n == 5 &&
        totalDendaRekursif(dtMuat.data, dtMuat.n) == 5000,
        "Uji 23 (Fitur 3.1a): Simpan & muat ulang data ke/dari berkas teks (<fstream>)");

    // Hapus berkas sementara pengujian
    remove((prefixUji + "_buku.txt").c_str());
    remove((prefixUji + "_anggota.txt").c_str());
    remove((prefixUji + "_transaksi.txt").c_str());

    // ========================================================================
    // PENGUJIAN MEMORI DINAMIS (BEBAS KEBOCORAN MEMORI)
    // ========================================================================
    bebaskan(db);
    bebaskan(da);
    bebaskan(dt);
    bebaskan(dbMuat);
    bebaskan(daMuat);
    bebaskan(dtMuat);
    cek(db.data == nullptr && da.data == nullptr && dt.data == nullptr &&
        dbMuat.data == nullptr && daMuat.data == nullptr && dtMuat.data == nullptr,
        "Uji 24 (Memori): Seluruh memori dinamis dibebaskan (nullptr)");

    cout << "\nRingkasan Pengujian Lengkap F1-F8: " << lulus << " lulus, " << gagal << " gagal.\n";
    return (gagal == 0) ? 0 : 1;
}
