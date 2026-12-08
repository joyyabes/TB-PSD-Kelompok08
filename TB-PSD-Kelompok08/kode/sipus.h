// sipus.h - Definisi konstanta, tipe data (struct), dan prototipe fungsi SiPus (F1 - F8 + File I/O)
#ifndef SIPUS_H
#define SIPUS_H

#include <string>

using namespace std;

// Konstanta sistem perpustakaan
const int JML_KATEGORI   = 5;     // Ukuran baris rekap kategori
const int JML_BULAN      = 12;    // Ukuran kolom rekap bulan
const int MAKS_PINJAM    = 3;     // Maksimum peminjaman aktif per anggota
const int DENDA_HARIAN   = 1000;  // Denda keterlambatan (Rupiah/hari)
const int LAMA_PINJAM    = 7;     // Durasi standar peminjaman (hari)
const int KAPASITAS_AWAL = 4;     // Kapasitas awal array dinamis (maksimal 4)

// Struktur data tanggal
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

// Struktur data entitas Buku
struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int kategori;         // Indeks 0 .. JML_KATEGORI - 1
    int tahun;
    int stok;             // Jumlah eksemplar tersedia
    int totalDipinjam;    // Akumulasi frekuensi peminjaman
};

// Struktur data entitas Anggota
struct Anggota {
    string id;            // Format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam;     // Jumlah buku aktif dipinjam (0 .. MAKS_PINJAM)
};

// Struktur data entitas Transaksi
struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;   // Diisi saat buku dikembalikan
    bool selesai;
    int denda;
};

// Pembungkus array dinamis: pointer data, jumlah elemen aktif, dan kapasitas
struct DaftarBuku {
    Buku* data;
    int n;
    int kapasitas;
};

struct DaftarAnggota {
    Anggota* data;
    int n;
    int kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// ============================================================================
// MODUL BUKU (Mahasiswa A: Joy Yabes - F1, F5, F6)
// ============================================================================
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool validFormatKodeBuku(const string& kode);
string namaKategoriBuku(int indeks);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& dataBaru);
bool hapusBuku(DaftarBuku& d, const string& kode);
bool hapusBuku(DaftarBuku& d, const DaftarTransaksi& t, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKodeConst(const DaftarBuku& d, const string& kode);
void tampilBuku(const DaftarBuku& d);

// F5: Pencarian berdasarkan potongan judul (case-insensitive) & binary search rekursif kode
string keHurufKecil(const string& teks);
void cariJudul(const DaftarBuku& d, const string& kata);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);

// F6: Pengurutan manual (menukar record utuh, tanpa std::sort)
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);

// ============================================================================
// MODUL ANGGOTA (Mahasiswa B: Noel Tavaota Raya Duha - F2)
// ============================================================================
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool validFormatIdAnggota(const string& id);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id, const Anggota& dataBaru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggotaConst(const DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

// ============================================================================
// MODUL TRANSAKSI (Mahasiswa B: Noel Tavaota Raya Duha - F3, F4, F8)
// ============================================================================
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
bool tanggalValid(const Tanggal& tgl);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal hitungBatasKembali(const Tanggal& tglPinjam, int lamaHari);
void hitungKeterlambatan(const Tanggal& tglPinjam, const Tanggal& tglKembali,
                         int& hariTerlambat, int& denda);
bool adaPinjamanAktifBuku(const DaftarTransaksi& t, const string& kodeBuku);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl);
const Transaksi* cariTransaksiConst(const DaftarTransaksi& t, int nomor);
void tampilTransaksi(const DaftarTransaksi& t, bool hanyaAktif = false);

// F8: Fungsi rekursif pada array of struct Transaksi
int totalDendaRekursif(const Transaksi arr[], int n);
int hitungRiwayatAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                                 const string& idAnggota);
int totalDendaAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                               const string& idAnggota);
void cetakRiwayatAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                                  const string& idAnggota);
void tampilRiwayatAnggota(const DaftarTransaksi& t, const DaftarAnggota& a,
                          const string& idAnggota);

// ============================================================================
// MODUL LAPORAN & PENYIMPANAN BERKAS (Mahasiswa B & Tim - F7 + Fitur Tambahan)
// ============================================================================
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);

// Fitur Tambahan 3.1a: Penyimpanan & pemuatan data ke/dari berkas teks (<fstream>)
bool simpanSemuaData(const DaftarBuku& b, const DaftarAnggota& a,
                     const DaftarTransaksi& t, const string& prefix = "sipus_data");
bool muatSemuaData(DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, const string& prefix = "sipus_data");

#endif // SIPUS_H
