// transaksi.cpp - Implementasi Modul Transaksi (F3: Pinjam, F4: Kembali, F8: Rekursi Transaksi)
#include <iostream>
#include <iomanip>
#include <sstream>
#include "sipus.h"

using namespace std;

// Fungsi internal untuk menggandakan kapasitas array dinamis transaksi
static void perbesarKapasitas(DaftarTransaksi& d) {
    int kapasitasBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Transaksi* blokBaru = new Transaksi[kapasitasBaru];

    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }

    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapasitasBaru;
}

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal <= 0 || kapasitasAwal > KAPASITAS_AWAL) {
        kapasitasAwal = KAPASITAS_AWAL;
    }
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

static int jumlahHariBulan(int bulan, int tahun) {
    const int hariPerBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > 12) return 0;
    if (bulan == 2 && tahunKabisat(tahun)) return 29;
    return hariPerBulan[bulan - 1];
}

bool tanggalValid(const Tanggal& tgl) {
    if (tgl.tahun < 1900 || tgl.tahun > 2100) return false;
    if (tgl.bulan < 1 || tgl.bulan > 12) return false;
    int maksHari = jumlahHariBulan(tgl.bulan, tgl.tahun);
    return (tgl.hari >= 1 && tgl.hari <= maksHari);
}

// Konversi tanggal Gregorian ke nomor hari absolut untuk perhitungan selisih eksak
static long hitungHariAbsolut(const Tanggal& tgl) {
    int y = tgl.tahun;
    int m = tgl.bulan;
    int d = tgl.hari;
    if (m <= 2) {
        y -= 1;
        m += 12;
    }
    return 365L * y + y / 4 - y / 100 + y / 400 + (153L * m - 457) / 5 + d - 306;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return static_cast<int>(hitungHariAbsolut(akhir) - hitungHariAbsolut(awal));
}

Tanggal hitungBatasKembali(const Tanggal& tglPinjam, int lamaHari) {
    Tanggal hasil = tglPinjam;
    for (int i = 0; i < lamaHari; ++i) {
        hasil.hari++;
        int maks = jumlahHariBulan(hasil.bulan, hasil.tahun);
        if (hasil.hari > maks) {
            hasil.hari = 1;
            hasil.bulan++;
            if (hasil.bulan > 12) {
                hasil.bulan = 1;
                hasil.tahun++;
            }
        }
    }
    return hasil;
}

// Fungsi dengan parameter keluaran (output parameters: hariTerlambat dan denda)
void hitungKeterlambatan(const Tanggal& tglPinjam, const Tanggal& tglKembali,
                         int& hariTerlambat, int& denda) {
    int durasi = selisihHari(tglPinjam, tglKembali);
    if (durasi > LAMA_PINJAM) {
        hariTerlambat = durasi - LAMA_PINJAM;
        denda = hariTerlambat * DENDA_HARIAN;
    } else {
        hariTerlambat = 0;
        denda = 0;
    }
}

bool adaPinjamanAktifBuku(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; ++i) {
        if (!t.data[i].selesai && t.data[i].kodeBuku == kodeBuku) {
            return true;
        }
    }
    return false;
}

const Transaksi* cariTransaksiConst(const DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].nomor == nomor) {
            return &t.data[i];
        }
    }
    return nullptr;
}

// ============================================================================
// F3: PEMINJAMAN BUKU
// ============================================================================
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) return false; // Anggota tidak terdaftar

    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) return false; // Buku tidak ditemukan

    if (ag->sedangPinjam >= MAKS_PINJAM) return false; // Batas maks 3 buku tercapai
    if (bk->stok <= 0) return false;                   // Stok buku habis

    if (t.n == t.kapasitas) {
        perbesarKapasitas(t);
    }

    Transaksi baru;
    baru.nomor      = (t.n == 0) ? 1 : (t.data[t.n - 1].nomor + 1);
    baru.idAnggota  = idAg;
    baru.kodeBuku   = kodeBk;
    baru.tglPinjam  = tgl;
    baru.tglKembali = {0, 0, 0};
    baru.selesai    = false;
    baru.denda      = 0;

    // Ubah data buku dan anggota sekaligus melalui pointer
    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;

    t.data[t.n] = baru;
    t.n++;
    return true;
}

// ============================================================================
// F4: PENGEMBALIAN BUKU BESERTA PERHITUNGAN KETERLAMBATAN DAN DENDA
// ============================================================================
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    Transaksi* trx = nullptr;
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].nomor == nomor) {
            trx = &t.data[i];
            break;
        }
    }

    if (trx == nullptr || trx->selesai) return false; // Tidak ada atau sudah dikembalikan
    if (selisihHari(trx->tglPinjam, tgl) < 0) return false; // Tanggal kembali < tanggal pinjam

    int hariTerlambat = 0;
    int denda = 0;
    hitungKeterlambatan(trx->tglPinjam, tgl, hariTerlambat, denda);

    trx->tglKembali = tgl;
    trx->selesai    = true;
    trx->denda      = denda;

    Buku* bk = cariKode(b, trx->kodeBuku);
    if (bk != nullptr) {
        bk->stok++;
    }

    Anggota* ag = cariAnggota(a, trx->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) {
        ag->sedangPinjam--;
    }

    return true;
}

static string formatTanggal(const Tanggal& tgl) {
    if (tgl.hari == 0 && tgl.bulan == 0 && tgl.tahun == 0) return "-";
    ostringstream oss;
    oss << setfill('0') << setw(2) << tgl.hari << "/"
        << setw(2) << tgl.bulan << "/" << tgl.tahun;
    return oss.str();
}

void tampilTransaksi(const DaftarTransaksi& t, bool hanyaAktif) {
    cout << "\n---------------------------------------------------------------------------------------------\n";
    cout << left
         << setw(7)  << "No"
         << setw(11) << "ID Agt"
         << setw(11) << "Kode Bk"
         << setw(14) << "Tgl Pinjam"
         << setw(14) << "Tgl Kembali"
         << setw(16) << "Status"
         << setw(12) << "Denda (Rp)" << "\n";
    cout << "---------------------------------------------------------------------------------------------\n";

    int tampilCount = 0;
    for (int i = 0; i < t.n; ++i) {
        if (hanyaAktif && t.data[i].selesai) continue;
        cout << left
             << setw(7)  << t.data[i].nomor
             << setw(11) << t.data[i].idAnggota
             << setw(11) << t.data[i].kodeBuku
             << setw(14) << formatTanggal(t.data[i].tglPinjam)
             << setw(14) << formatTanggal(t.data[i].tglKembali)
             << setw(16) << (t.data[i].selesai ? "Dikembalikan" : "Dipinjam")
             << setw(12) << t.data[i].denda << "\n";
        tampilCount++;
    }

    if (tampilCount == 0) {
        cout << (hanyaAktif ? "Tidak ada transaksi peminjaman aktif.\n"
                            : "Belum ada data transaksi tersimpan.\n");
    }
    cout << "---------------------------------------------------------------------------------------------\n";
    cout << "Total transaksi tersimpan: " << t.n << " | Kapasitas array dinamis: " << t.kapasitas << "\n";
}

// ============================================================================
// F8: FUNGSI REKURSIF TOTAL DENDA & RIWAYAT TRANSAKSI SEORANG ANGGOTA
// ============================================================================

// 1. Menghitung total denda seluruh transaksi secara rekursif
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) {
        return 0; // Basis: tidak ada elemen tersisa
    }
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// 2. Menghitung jumlah riwayat transaksi milik seorang anggota secara rekursif
int hitungRiwayatAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                                 const string& idAnggota) {
    if (indeks >= n) {
        return 0; // Basis: seluruh elemen array telah diperiksa
    }
    int cocok = (arr[indeks].idAnggota == idAnggota) ? 1 : 0;
    return cocok + hitungRiwayatAnggotaRekursif(arr, indeks + 1, n, idAnggota);
}

// 3. Menghitung total akumulasi denda khusus seorang anggota secara rekursif
int totalDendaAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                               const string& idAnggota) {
    if (indeks >= n) {
        return 0; // Basis: akhir array transaksi tercapai
    }
    int dendaIni = (arr[indeks].idAnggota == idAnggota) ? arr[indeks].denda : 0;
    return dendaIni + totalDendaAnggotaRekursif(arr, indeks + 1, n, idAnggota);
}

// 4. Mencetak baris riwayat transaksi seorang anggota secara kronologis (rekursi ekor)
void cetakRiwayatAnggotaRekursif(const Transaksi arr[], int indeks, int n,
                                  const string& idAnggota) {
    if (indeks >= n) {
        return; // Basis: selesai menelusuri seluruh array
    }
    if (arr[indeks].idAnggota == idAnggota) {
        cout << left
             << setw(7)  << arr[indeks].nomor
             << setw(11) << arr[indeks].kodeBuku
             << setw(14) << formatTanggal(arr[indeks].tglPinjam)
             << setw(14) << formatTanggal(arr[indeks].tglKembali)
             << setw(16) << (arr[indeks].selesai ? "Dikembalikan" : "Dipinjam")
             << setw(12) << arr[indeks].denda << "\n";
    }
    cetakRiwayatAnggotaRekursif(arr, indeks + 1, n, idAnggota);
}

void tampilRiwayatAnggota(const DaftarTransaksi& t, const DaftarAnggota& a,
                          const string& idAnggota) {
    const Anggota* ag = cariAnggotaConst(a, idAnggota);
    if (ag == nullptr) {
        cout << ">> Anggota dengan ID " << idAnggota << " tidak ditemukan.\n";
        return;
    }

    cout << "\n=== Riwayat Transaksi Anggota: " << ag->id << " - " << ag->nama
         << " (" << ag->prodi << ") ===\n";
    cout << "-------------------------------------------------------------------------------\n";
    cout << left
         << setw(7)  << "No"
         << setw(11) << "Kode Bk"
         << setw(14) << "Tgl Pinjam"
         << setw(14) << "Tgl Kembali"
         << setw(16) << "Status"
         << setw(12) << "Denda (Rp)" << "\n";
    cout << "-------------------------------------------------------------------------------\n";

    int jmlRiwayat = hitungRiwayatAnggotaRekursif(t.data, 0, t.n, idAnggota);
    if (jmlRiwayat == 0) {
        cout << "Anggota ini belum memiliki riwayat peminjaman.\n";
    } else {
        cetakRiwayatAnggotaRekursif(t.data, 0, t.n, idAnggota);
    }

    int dendaAnggota = totalDendaAnggotaRekursif(t.data, 0, t.n, idAnggota);
    cout << "-------------------------------------------------------------------------------\n";
    cout << "Total transaksi anggota : " << jmlRiwayat << " transaksi\n";
    cout << "Total denda anggota     : Rp" << dendaAnggota << "\n";
}
