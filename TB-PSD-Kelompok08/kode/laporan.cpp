// laporan.cpp - Implementasi Modul Laporan 2D (F7) & Penyimpanan Berkas <fstream> (Fitur 3.1a)
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "sipus.h"

using namespace std;

// ============================================================================
// F7: LAPORAN REKAP PEMINJAMAN PER KATEGORI x BULAN (ARRAY 2D 5 x 12)
// ============================================================================
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]) {
    // 1. Inisialisasi seluruh sel matriks 5 x 12 ke 0 menggunakan perulangan bersarang
    for (int k = 0; k < JML_KATEGORI; ++k) {
        for (int m = 0; m < JML_BULAN; ++m) {
            rekap[k][m] = 0;
        }
    }

    // 2. Agregasi frekuensi peminjaman berdasarkan kategori buku & bulan pinjam
    for (int i = 0; i < t.n; ++i) {
        int bulan = t.data[i].tglPinjam.bulan;
        if (bulan < 1 || bulan > JML_BULAN) continue;

        const Buku* bk = cariKodeConst(b, t.data[i].kodeBuku);
        if (bk != nullptr && bk->kategori >= 0 && bk->kategori < JML_KATEGORI) {
            rekap[bk->kategori][bulan - 1]++;
        }
    }
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    const string namaBulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
        "Jul", "Agu", "Sep", "Okt", "Nov", "Des"
    };

    int totalKolom[JML_BULAN] = {0};
    int grandTotal = 0;
    int idxTerpopuler = 0;
    int maksKategori = -1;

    cout << "\n========================================================================================================\n";
    cout << "                              REKAP PEMINJAMAN BUKU PER KATEGORI x BULAN                                \n";
    cout << "========================================================================================================\n";
    cout << left << setw(15) << "Kategori";
    for (int m = 0; m < JML_BULAN; ++m) {
        cout << right << setw(6) << namaBulan[m];
    }
    cout << right << setw(9) << "Total" << "\n";
    cout << "--------------------------------------------------------------------------------------------------------\n";

    // Perulangan bersarang untuk mencetak matriks 5 x 12 sekaligus menghitung total baris & kolom
    for (int k = 0; k < JML_KATEGORI; ++k) {
        int totalBaris = 0;
        cout << left << setw(15) << namaKategori[k];
        for (int m = 0; m < JML_BULAN; ++m) {
            cout << right << setw(6) << rekap[k][m];
            totalBaris += rekap[k][m];
            totalKolom[m] += rekap[k][m];
        }
        cout << right << setw(9) << totalBaris << "\n";
        grandTotal += totalBaris;

        if (totalBaris > maksKategori) {
            maksKategori = totalBaris;
            idxTerpopuler = k;
        }
    }

    cout << "--------------------------------------------------------------------------------------------------------\n";
    cout << left << setw(15) << "Total";
    for (int m = 0; m < JML_BULAN; ++m) {
        cout << right << setw(6) << totalKolom[m];
    }
    cout << right << setw(9) << grandTotal << "\n";
    cout << "========================================================================================================\n";

    if (grandTotal == 0) {
        cout << ">> Kategori terpopuler: Belum ada data peminjaman tercatat.\n";
    } else {
        cout << ">> Kategori terpopuler: " << namaKategori[idxTerpopuler]
             << " (" << maksKategori << " peminjaman)\n";
    }
}

// ============================================================================
// FITUR TAMBAHAN 3.1a: PENYIMPANAN & PEMUATAN BERKAS TEKS (<fstream>)
// ============================================================================
bool simpanSemuaData(const DaftarBuku& b, const DaftarAnggota& a,
                     const DaftarTransaksi& t, const string& prefix) {
    ofstream fBuku(prefix + "_buku.txt");
    ofstream fAnggota(prefix + "_anggota.txt");
    ofstream fTransaksi(prefix + "_transaksi.txt");

    if (!fBuku.is_open() || !fAnggota.is_open() || !fTransaksi.is_open()) {
        return false;
    }

    // Simpan data buku: kode|judul|penulis|kategori|tahun|stok|totalDipinjam
    for (int i = 0; i < b.n; ++i) {
        fBuku << b.data[i].kode << "|"
              << b.data[i].judul << "|"
              << b.data[i].penulis << "|"
              << b.data[i].kategori << "|"
              << b.data[i].tahun << "|"
              << b.data[i].stok << "|"
              << b.data[i].totalDipinjam << "\n";
    }

    // Simpan data anggota: id|nama|prodi|sedangPinjam
    for (int i = 0; i < a.n; ++i) {
        fAnggota << a.data[i].id << "|"
                 << a.data[i].nama << "|"
                 << a.data[i].prodi << "|"
                 << a.data[i].sedangPinjam << "\n";
    }

    // Simpan data transaksi: nomor|idAnggota|kodeBuku|hP|bP|tP|hK|bK|tK|selesai|denda
    for (int i = 0; i < t.n; ++i) {
        fTransaksi << t.data[i].nomor << "|"
                   << t.data[i].idAnggota << "|"
                   << t.data[i].kodeBuku << "|"
                   << t.data[i].tglPinjam.hari << "|"
                   << t.data[i].tglPinjam.bulan << "|"
                   << t.data[i].tglPinjam.tahun << "|"
                   << t.data[i].tglKembali.hari << "|"
                   << t.data[i].tglKembali.bulan << "|"
                   << t.data[i].tglKembali.tahun << "|"
                   << (t.data[i].selesai ? 1 : 0) << "|"
                   << t.data[i].denda << "\n";
    }

    return true;
}

static void perbesarTransaksiMuat(DaftarTransaksi& d) {
    int kapasitasBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Transaksi* blokBaru = new Transaksi[kapasitasBaru];
    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapasitasBaru;
}

bool muatSemuaData(DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, const string& prefix) {
    ifstream fBuku(prefix + "_buku.txt");
    ifstream fAnggota(prefix + "_anggota.txt");
    ifstream fTransaksi(prefix + "_transaksi.txt");

    if (!fBuku.is_open() || !fAnggota.is_open() || !fTransaksi.is_open()) {
        return false;
    }

    // Reset seluruh array dinamis dengan kapasitas awal 4 sebelum memuat ulang
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
    inisialisasi(b, KAPASITAS_AWAL);
    inisialisasi(a, KAPASITAS_AWAL);
    inisialisasi(t, KAPASITAS_AWAL);

    string baris;

    // 1. Muat Buku
    while (getline(fBuku, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string seg[7];
        bool valid = true;
        for (int i = 0; i < 7; ++i) {
            if (!getline(ss, seg[i], '|')) {
                valid = false;
                break;
            }
        }
        if (!valid) continue;
        Buku item;
        item.kode          = seg[0];
        item.judul         = seg[1];
        item.penulis       = seg[2];
        item.kategori      = stoi(seg[3]);
        item.tahun         = stoi(seg[4]);
        item.stok          = stoi(seg[5]);
        item.totalDipinjam = stoi(seg[6]);
        tambahBuku(b, item);
    }

    // 2. Muat Anggota
    while (getline(fAnggota, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string seg[4];
        bool valid = true;
        for (int i = 0; i < 4; ++i) {
            if (!getline(ss, seg[i], '|')) {
                valid = false;
                break;
            }
        }
        if (!valid) continue;
        Anggota item;
        item.id           = seg[0];
        item.nama         = seg[1];
        item.prodi        = seg[2];
        item.sedangPinjam = stoi(seg[3]);
        tambahAnggota(a, item);
    }

    // 3. Muat Transaksi
    while (getline(fTransaksi, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string seg[11];
        bool valid = true;
        for (int i = 0; i < 11; ++i) {
            if (!getline(ss, seg[i], '|')) {
                valid = false;
                break;
            }
        }
        if (!valid) continue;
        if (t.n == t.kapasitas) {
            perbesarTransaksiMuat(t);
        }
        Transaksi trx;
        trx.nomor            = stoi(seg[0]);
        trx.idAnggota        = seg[1];
        trx.kodeBuku         = seg[2];
        trx.tglPinjam.hari   = stoi(seg[3]);
        trx.tglPinjam.bulan  = stoi(seg[4]);
        trx.tglPinjam.tahun  = stoi(seg[5]);
        trx.tglKembali.hari  = stoi(seg[6]);
        trx.tglKembali.bulan = stoi(seg[7]);
        trx.tglKembali.tahun = stoi(seg[8]);
        trx.selesai          = (stoi(seg[9]) != 0);
        trx.denda            = stoi(seg[10]);
        t.data[t.n++] = trx;
    }

    return true;
}
