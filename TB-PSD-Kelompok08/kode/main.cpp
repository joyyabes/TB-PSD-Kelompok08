// main.cpp - Program Utama SiPus (Integrasi F1 - F5)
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

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    // Kapasitas awal = 4 agar mekanisme pembesaran kapasitas teruji
    inisialisasi(buku, KAPASITAS_AWAL);
    inisialisasi(anggota, KAPASITAS_AWAL);
    inisialisasi(transaksi, KAPASITAS_AWAL);

    int pilihan;
    do {
        cout << "\n===== SiPus: Sistem Peminjaman Perpustakaan Mini (F1 - F5) =====\n"
             << "1. Kelola Buku (F1)\n"
             << "2. Kelola Anggota (F2)\n"
             << "3. Daftar Buku\n"
             << "4. Daftar Anggota\n"
             << "5. Pinjam Buku (F3)\n"
             << "6. Kembalikan Buku & Riwayat Transaksi (F4)\n"
             << "7. Cari Buku (F5)\n"
             << "0. Keluar\n";
        pilihan = bacaBilangan("Pilihan: ");

        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: tampilBuku(buku); break;
            case 4: tampilAnggota(anggota); break;
            case 5: menuPinjam(transaksi, buku, anggota); break;
            case 6: menuKembali(transaksi, buku, anggota); break;
            case 7: menuCariBuku(buku); break;
            case 0: cout << "Terima kasih telah menggunakan SiPus.\n"; break;
            default: cout << ">> Pilihan menu tidak tersedia.\n"; break;
        }
    } while (pilihan != 0);

    // Bebaskan seluruh memori dinamis sebelum program selesai
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
