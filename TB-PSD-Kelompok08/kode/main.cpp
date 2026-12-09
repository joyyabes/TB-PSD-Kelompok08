// main.cpp - Program Utama SiPus (Integrasi Lengkap F1 - F8 & Penyimpanan Berkas <fstream>)
#include <iostream>
#include <iomanip>
#include <limits>
#include "sipus.h"

using namespace std;

static int bacaBilangan(const string& prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << ">> Masukan harus berupa angka. Silakan ulangi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }  
}

static Tanggal bacaTanggal(const string& prompt) {
    Tanggal tgl;
    while (true) {
        cout << prompt;
        if (cin >> tgl.hari >> tgl.bulan >> tgl.tahun) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (tanggalValid(tgl)) {
                return tgl;
            }
            cout << ">> Tanggal tidak valid secara kalender. Silakan ulangi.\n";
        } else {
            cout << ">> Format tanggal salah (gunakan: DD MM YYYY). Silakan ulangi.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// ============================================================================
// MENU F1: KELOLA BUKU
// ============================================================================
static void menuBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi) {
    int pilih;
    do {
        cout << "\n--- Menu Kelola Buku (F1) ---\n"
             << "1. Tambah Buku\n"
             << "2. Ubah Data Buku\n"
             << "3. Hapus Buku\n"
             << "4. Tampilkan Daftar Buku\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            Buku b;
            cout << "Kode Buku (BK-xxx) : "; getline(cin, b.kode);
            cout << "Judul Buku         : "; getline(cin, b.judul);
            cout << "Penulis            : "; getline(cin, b.penulis);
            cout << "Kategori (0=Pemrograman, 1=Basis Data, 2=Jaringan, 3=Matematika, 4=Umum)\n";
            b.kategori = bacaBilangan("Pilih Kategori     : ");
            b.tahun    = bacaBilangan("Tahun Terbit       : ");
            b.stok     = bacaBilangan("Jumlah Stok        : ");
            b.totalDipinjam = 0;

            if (tambahBuku(buku, b)) {
                cout << ">> Berhasil menambahkan buku " << b.kode << ".\n";
            } else {
                cout << ">> Gagal: periksa format BK-xxx, duplikasi kode, atau nilai isian.\n";
            }
        } else if (pilih == 2) {
            string kode;
            cout << "Masukkan Kode Buku yang akan diubah: "; getline(cin, kode);
            if (cariKodeConst(buku, kode) == nullptr) {
                cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
                continue;
            }
            Buku baru;
            baru.kode = kode;
            cout << "Judul Baru         : "; getline(cin, baru.judul);
            cout << "Penulis Baru       : "; getline(cin, baru.penulis);
            baru.kategori = bacaBilangan("Kategori Baru (0-4): ");
            baru.tahun    = bacaBilangan("Tahun Terbit Baru  : ");
            baru.stok     = bacaBilangan("Stok Baru          : ");
            baru.totalDipinjam = 0;

            if (ubahBuku(buku, kode, baru)) {
                cout << ">> Data buku berhasil diperbarui.\n";
            } else {
                cout << ">> Gagal memperbarui data buku.\n";
            }
        } else if (pilih == 3) {
            string kode;
            cout << "Masukkan Kode Buku yang akan dihapus: "; getline(cin, kode);
            if (hapusBuku(buku, transaksi, kode)) {
                cout << ">> Buku " << kode << " berhasil dihapus.\n";
            } else {
                cout << ">> Gagal menghapus: buku tidak ditemukan atau masih sedang dipinjam.\n";
            }
        } else if (pilih == 4) {
            tampilBuku(buku);
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU F2: KELOLA ANGGOTA
// ============================================================================
static void menuAnggota(DaftarAnggota& anggota) {
    int pilih;
    do {
        cout << "\n--- Menu Kelola Anggota (F2) ---\n"
             << "1. Tambah Anggota\n"
             << "2. Ubah Data Anggota\n"
             << "3. Tampilkan Daftar Anggota\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            Anggota a;
            cout << "ID Anggota (AG-xxx): "; getline(cin, a.id);
            cout << "Nama Lengkap       : "; getline(cin, a.nama);
            cout << "Program Studi      : "; getline(cin, a.prodi);
            a.sedangPinjam = 0;

            if (tambahAnggota(anggota, a)) {
                cout << ">> Berhasil menambahkan anggota " << a.id << ".\n";
            } else {
                cout << ">> Gagal: periksa format AG-xxx, duplikasi ID, atau isian kosong.\n";
            }
        } else if (pilih == 2) {
            string id;
            cout << "Masukkan ID Anggota yang akan diubah: "; getline(cin, id);
            if (cariAnggotaConst(anggota, id) == nullptr) {
                cout << ">> Anggota dengan ID " << id << " tidak ditemukan.\n";
                continue;
            }
            Anggota baru;
            baru.id = id;
            cout << "Nama Baru          : "; getline(cin, baru.nama);
            cout << "Program Studi Baru : "; getline(cin, baru.prodi);
            baru.sedangPinjam = 0;

            if (ubahAnggota(anggota, id, baru)) {
                cout << ">> Data anggota berhasil diperbarui.\n";
            } else {
                cout << ">> Gagal memperbarui data anggota.\n";
            }
        } else if (pilih == 3) {
            tampilAnggota(anggota);
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU F3: PEMINJAMAN BUKU
// ============================================================================
static void menuPinjam(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    cout << "\n--- Peminjaman Buku (F3) ---\n";
    string idAg, kodeBk;
    cout << "ID anggota (AG-xxx) : "; getline(cin, idAg);
    cout << "Kode buku (BK-xxx)  : "; getline(cin, kodeBk);
    Tanggal tgl = bacaTanggal("Tanggal (DD MM YYYY): ");

    if (pinjamBuku(transaksi, buku, anggota, idAg, kodeBk, tgl)) {
        const Transaksi& trxBaru = transaksi.data[transaksi.n - 1];
        Tanggal batas = hitungBatasKembali(tgl, LAMA_PINJAM);
        cout << ">> Berhasil. Nomor transaksi: " << trxBaru.nomor << "\n";
        cout << ">> Batas kembali: "
             << setfill('0') << setw(2) << batas.hari << "/"
             << setw(2) << batas.bulan << "/" << batas.tahun
             << " (" << LAMA_PINJAM << " hari)\n" << setfill(' ');
    } else {
        cout << ">> Gagal memproses peminjaman:\n"
             << "   Pastikan ID anggota & kode buku terdaftar, stok > 0, dan pinjaman aktif < "
             << MAKS_PINJAM << " buku.\n";
    }
}

// ============================================================================
// MENU F4: PENGEMBALIAN BUKU
// ============================================================================
static void menuKembali(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    int pilih;
    do {
        cout << "\n--- Pengembalian Buku & Transaksi (F4) ---\n"
             << "1. Proses Pengembalian Buku\n"
             << "2. Tampilkan Peminjaman Aktif\n"
             << "3. Tampilkan Seluruh Riwayat Transaksi\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            int nomor = bacaBilangan("Nomor Transaksi       : ");
            const Transaksi* info = cariTransaksiConst(transaksi, nomor);
            if (info == nullptr || info->selesai) {
                cout << ">> Nomor transaksi tidak ditemukan atau buku sudah dikembalikan.\n";
                continue;
            }
            Tanggal tglKembali = bacaTanggal("Tanggal Kembali (DD MM YYYY): ");
            if (kembalikanBuku(transaksi, buku, anggota, nomor, tglKembali)) {
                const Transaksi* hasil = cariTransaksiConst(transaksi, nomor);
                int lama = selisihHari(hasil->tglPinjam, hasil->tglKembali);
                int telat = (lama > LAMA_PINJAM) ? (lama - LAMA_PINJAM) : 0;
                cout << ">> Pengembalian berhasil diproses.\n";
                cout << ">> Lama pinjam: " << lama << " hari | Keterlambatan: "
                     << telat << " hari | Denda: Rp" << hasil->denda << "\n";
            } else {
                cout << ">> Gagal: tanggal pengembalian tidak boleh sebelum tanggal pinjam.\n";
            }
        } else if (pilih == 2) {
            tampilTransaksi(transaksi, true);
        } else if (pilih == 3) {
            tampilTransaksi(transaksi, false);
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU F5: PENCARIAN BUKU (JUDUL & BINARY SEARCH REKURSIF KODE)
// ============================================================================
static void menuCariBuku(DaftarBuku& buku) {
    int pilih;
    do {
        cout << "\n--- Menu Cari Buku (F5) ---\n"
             << "1. Cari Berdasarkan Potongan Judul (Tidak Peka Huruf Besar/Kecil)\n"
             << "2. Cari Berdasarkan Kode Buku (Binary Search Rekursif)\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            string kata;
            cout << "Masukkan potongan judul: "; getline(cin, kata);
            cariJudul(buku, kata);
        } else if (pilih == 2) {
            string kode;
            cout << "Masukkan kode buku (BK-xxx): "; getline(cin, kode);
            if (buku.n == 0) {
                cout << ">> Daftar buku masih kosong.\n";
                continue;
            }
            // Syarat binary search: array harus terurut menaik berdasarkan kode
            urutkanKode(buku);
            int idx = binarySearchKode(buku.data, 0, buku.n - 1, kode);
            if (idx != -1) {
                const Buku& bk = buku.data[idx];
                cout << "\n>> Buku ditemukan pada indeks [" << idx << "]:\n"
                     << "   Kode     : " << bk.kode << "\n"
                     << "   Judul    : " << bk.judul << "\n"
                     << "   Penulis  : " << bk.penulis << "\n"
                     << "   Kategori : " << namaKategoriBuku(bk.kategori) << "\n"
                     << "   Tahun    : " << bk.tahun << "\n"
                     << "   Stok     : " << bk.stok << " (Total dipinjam: " << bk.totalDipinjam << "x)\n";
            } else {
                cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
            }
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU F6: PENGURUTAN BUKU MANUAL
// ============================================================================
static void menuUrutkanBuku(DaftarBuku& buku) {
    if (buku.n == 0) {
        cout << ">> Daftar buku masih kosong.\n";
        return;
    }

    int pilih;
    do {
        cout << "\n--- Menu Urutkan Buku (F6 - Manual Selection Sort) ---\n"
             << "1. Urutkan Berdasarkan Kode Buku (A - Z)\n"
             << "2. Urutkan Berdasarkan Judul Buku (A - Z)\n"
             << "3. Urutkan Berdasarkan Jumlah Dipinjam (Terpopuler)\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            urutkanKode(buku);
            cout << ">> Koleksi buku berhasil diurutkan berdasarkan Kode (A-Z).\n";
            tampilBuku(buku);
        } else if (pilih == 2) {
            urutkanJudul(buku);
            cout << ">> Koleksi buku berhasil diurutkan berdasarkan Judul (A-Z).\n";
            tampilBuku(buku);
        } else if (pilih == 3) {
            urutkanDipinjam(buku);
            cout << ">> Koleksi buku berhasil diurutkan berdasarkan Jumlah Dipinjam.\n";
            tampilBuku(buku);
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU F7: LAPORAN REKAP PEMINJAMAN PER KATEGORI x BULAN (ARRAY 2D)
// ============================================================================
static void menuLaporanBulanan(const DaftarTransaksi& transaksi, const DaftarBuku& buku) {
    int rekap[JML_KATEGORI][JML_BULAN];
    const string namaKategori[JML_KATEGORI] = {
        "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
    };

    isiRekap(transaksi, buku, rekap);
    tampilRekap(rekap, namaKategori);
}

// ============================================================================
// MENU F8: REKAP TOTAL DENDA & RIWAYAT ANGGOTA REKURSIF
// ============================================================================
static void menuRekursiDendaRiwayat(const DaftarTransaksi& transaksi,
                                    const DaftarAnggota& anggota) {
    int pilih;
    do {
        cout << "\n--- Menu Total Denda & Riwayat Anggota (F8 - Rekursif) ---\n"
             << "1. Tampilkan Total Denda Seluruh Transaksi (Rekursif)\n"
             << "2. Tampilkan Riwayat & Total Denda Seorang Anggota (Rekursif)\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            int totalDenda = totalDendaRekursif(transaksi.data, transaksi.n);
            cout << "\n>> Jumlah seluruh transaksi tercatat : " << transaksi.n << " transaksi\n";
            cout << ">> Total akumulasi denda keseluruhan  : Rp" << totalDenda << "\n";
        } else if (pilih == 2) {
            string idAg;
            cout << "Masukkan ID Anggota (AG-xxx): ";
            getline(cin, idAg);
            tampilRiwayatAnggota(transaksi, anggota, idAg);
        }
    } while (pilih != 0);
}

// ============================================================================
// MENU FITUR TAMBAHAN 3.1a: SIMPAN & MUAT DATA BERKAS TEKS (<fstream>)
// ============================================================================
static void menuBerkas(DaftarBuku& buku, DaftarAnggota& anggota,
                       DaftarTransaksi& transaksi) {
    int pilih;
    do {
        cout << "\n--- Menu Penyimpanan Berkas Teks (Fitur Tambahan <fstream>) ---\n"
             << "1. Simpan Seluruh Data ke Berkas (sipus_data_*.txt)\n"
             << "2. Muat Seluruh Data dari Berkas (sipus_data_*.txt)\n"
             << "0. Kembali ke Menu Utama\n";
        pilih = bacaBilangan("Pilihan: ");

        if (pilih == 1) {
            if (simpanSemuaData(buku, anggota, transaksi, "sipus_data")) { // <--- PERBAIKAN 1
                cout << ">> Berhasil menyimpan " << buku.n << " buku, "
                     << anggota.n << " anggota, dan " << transaksi.n
                     << " transaksi ke berkas teks.\n";
            } else {
                cout << ">> Gagal membuka berkas untuk penyimpanan.\n";
            }
        } else if (pilih == 2) {
            if (muatSemuaData(buku, anggota, transaksi, "sipus_data")) { // <--- PERBAIKAN 1
                cout << ">> Berhasil memuat " << buku.n << " buku, "
                     << anggota.n << " anggota, dan " << transaksi.n
                     << " transaksi dari berkas teks.\n";
            } else {
                cout << ">> Berkas data belum ditemukan. Simpan data terlebih dahulu.\n";
            }
        }
    } while (pilih != 0);
}

static void muatDataAwal(DaftarBuku& buku, DaftarAnggota& anggota, DaftarTransaksi& transaksi) {
    // 4 buku awal (kapasitas penuh 4/4 agar ekspansi 4 -> 8 teruji saat tambah buku ke-5)
    tambahBuku(buku, {"BK-003", "Jaringan Komputer Dasar", "Andrew Tanenbaum", 2, 2020, 1, 0});
    tambahBuku(buku, {"BK-001", "Algoritma dan Struktur Data", "Rinaldi Munir", 0, 2022, 3, 0});
    tambahBuku(buku, {"BK-004", "Matematika Diskrit", "Kenneth Rosen", 3, 2019, 4, 0});
    tambahBuku(buku, {"BK-002", "Sistem Basis Data", "Abdul Kadir", 1, 2021, 2, 0});

    // 4 anggota awal (kapasitas penuh 4/4)
    tambahAnggota(anggota, {"AG-001", "Joy Yabes", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-002", "Noel Tavaota Raya Duha", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-003", "Made Suryawan", "Teknik Elektro", 0});
    tambahAnggota(anggota, {"AG-004", "Ni Luh Putu Ayu", "Ilmu Komputer", 0});

    // Riwayat transaksi selesai (untuk laporan F7 & rekursi denda F8)
    pinjamBuku(transaksi, buku, anggota, "AG-002", "BK-001", {10, 10, 2026});
    kembalikanBuku(transaksi, buku, anggota, 1, {17, 10, 2026}); // Tepat waktu (Rp0)

    pinjamBuku(transaksi, buku, anggota, "AG-003", "BK-001", {5, 11, 2026});
    kembalikanBuku(transaksi, buku, anggota, 2, {15, 11, 2026}); // Telat 3 hari (Rp3.000)

    pinjamBuku(transaksi, buku, anggota, "AG-002", "BK-002", {12, 11, 2026});
    kembalikanBuku(transaksi, buku, anggota, 3, {21, 11, 2026}); // Telat 2 hari (Rp2.000)

    // 3 peminjaman aktif pada AG-001 (batas maksimal 3 & stok BK-003 menjadi 0)
    pinjamBuku(transaksi, buku, anggota, "AG-001", "BK-001", {1, 12, 2026});
    pinjamBuku(transaksi, buku, anggota, "AG-001", "BK-002", {2, 12, 2026});
    pinjamBuku(transaksi, buku, anggota, "AG-001", "BK-003", {3, 12, 2026});
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    // Kapasitas awal = 4 agar mekanisme pembesaran kapasitas teruji
    inisialisasi(buku, KAPASITAS_AWAL);
    inisialisasi(anggota, KAPASITAS_AWAL);
    inisialisasi(transaksi, KAPASITAS_AWAL);

    // Isi data awal otomatis saat program dijalankan
    muatDataAwal(buku, anggota, transaksi); // <--- PERBAIKAN 2

    int pilihan;
    do {
        cout << "\n===== SiPus: Sistem Peminjaman Perpustakaan Mini =====\n"
             << "1. Kelola Buku (F1)\n"
             << "2. Kelola Anggota (F2)\n"
             << "3. Daftar Buku\n"
             << "4. Daftar Anggota\n"
             << "5. Pinjam Buku (F3)\n"
             << "6. Kembalikan Buku & Riwayat Transaksi (F4)\n"
             << "7. Cari Buku (F5)\n"
             << "8. Urutkan Buku (F6)\n"
             << "9. Laporan Bulanan Kategori x Bulan (F7)\n"
             << "10. Total Denda & Riwayat Anggota Rekursif (F8)\n"
             << "11. Simpan / Muat Data Berkas (<fstream>)\n"
             << "0. Keluar\n";
        pilihan = bacaBilangan("Pilihan: ");

        switch (pilihan) {
            case 1:  menuBuku(buku, transaksi); break;
            case 2:  menuAnggota(anggota); break;
            case 3:  tampilBuku(buku); break;
            case 4:  tampilAnggota(anggota); break;
            case 5:  menuPinjam(transaksi, buku, anggota); break;
            case 6:  menuKembali(transaksi, buku, anggota); break;
            case 7:  menuCariBuku(buku); break;
            case 8:  menuUrutkanBuku(buku); break;
            case 9:  menuLaporanBulanan(transaksi, buku); break;
            case 10: menuRekursiDendaRiwayat(transaksi, anggota); break;
            case 11: menuBerkas(buku, anggota, transaksi); break;
            case 0:  cout << "Terima kasih telah menggunakan SiPus.\n"; break;
            default: cout << ">> Pilihan menu tidak tersedia.\n"; break;
        }
    } while (pilihan != 0);

    // Bebaskan seluruh memori dinamis sebelum program selesai
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}