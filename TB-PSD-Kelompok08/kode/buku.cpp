// buku.cpp - Implementasi Modul Buku (F1: Kelola Buku, F5: Pencarian, F6: Pengurutan Manual)
#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

using namespace std;

// Fungsi internal untuk menggandakan kapasitas array dinamis buku
static void perbesarKapasitas(DaftarBuku& d) {
    int kapasitasBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Buku* blokBaru = new Buku[kapasitasBaru];

    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }

    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapasitasBaru;
}

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal <= 0 || kapasitasAwal > KAPASITAS_AWAL) {
        kapasitasAwal = KAPASITAS_AWAL;
    }
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool validFormatKodeBuku(const string& kode) {
    if (kode.length() != 6) return false;
    if (kode[0] != 'B' || kode[1] != 'K' || kode[2] != '-') return false;
    for (int i = 3; i < 6; ++i) {
        if (!isdigit(static_cast<unsigned char>(kode[i]))) {
            return false;
        }
    }
    return true;
}

string namaKategoriBuku(int indeks) {
    const string daftar[JML_KATEGORI] = {
        "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
    };
    if (indeks >= 0 && indeks < JML_KATEGORI) {
        return daftar[indeks];
    }
    return "Tidak Valid";
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

const Buku* cariKodeConst(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!validFormatKodeBuku(b.kode)) return false;
    if (b.judul.empty() || b.penulis.empty()) return false;
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (b.tahun < 1900 || b.tahun > 2100) return false;
    if (b.stok < 0 || b.totalDipinjam < 0) return false;
    if (cariKodeConst(d, b.kode) != nullptr) return false; // Tolak kode ganda

    if (d.n == d.kapasitas) {
        perbesarKapasitas(d);
    }

    d.data[d.n] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& dataBaru) {
    Buku* target = cariKode(d, kode);
    if (target == nullptr) return false;
    if (dataBaru.judul.empty() || dataBaru.penulis.empty()) return false;
    if (dataBaru.kategori < 0 || dataBaru.kategori >= JML_KATEGORI) return false;
    if (dataBaru.tahun < 1900 || dataBaru.tahun > 2100) return false;
    if (dataBaru.stok < 0) return false;

    target->judul    = dataBaru.judul;
    target->penulis  = dataBaru.penulis;
    target->kategori = dataBaru.kategori;
    target->tahun    = dataBaru.tahun;
    target->stok     = dataBaru.stok;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int indeks = -1;
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) return false;

    if (d.data[indeks].totalDipinjam > 0) {
        return false;
    }

    for (int i = indeks; i < d.n - 1; ++i) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

bool hapusBuku(DaftarBuku& d, const DaftarTransaksi& t, const string& kode) {
    int indeks = -1;
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) return false;

    // Aturan bisnis: buku yang masih sedang dipinjam tidak boleh dihapus
    if (adaPinjamanAktifBuku(t, kode)) {
        return false;
    }

    for (int i = indeks; i < d.n - 1; ++i) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

void tampilBuku(const DaftarBuku& d) {
    cout << "\n----------------------------------------------------------------------------------------\n";
    cout << left
         << setw(9)  << "Kode"
         << setw(26) << "Judul"
         << setw(18) << "Penulis"
         << setw(14) << "Kategori"
         << setw(7)  << "Tahun"
         << setw(6)  << "Stok"
         << setw(8)  << "Pinjam" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    if (d.n == 0) {
        cout << "Belum ada data buku tersimpan.\n";
    } else {
        for (int i = 0; i < d.n; ++i) {
            cout << left
                 << setw(9)  << d.data[i].kode
                 << setw(26) << d.data[i].judul.substr(0, 24)
                 << setw(18) << d.data[i].penulis.substr(0, 16)
                 << setw(14) << namaKategoriBuku(d.data[i].kategori)
                 << setw(7)  << d.data[i].tahun
                 << setw(6)  << d.data[i].stok
                 << setw(8)  << d.data[i].totalDipinjam << "\n";
        }
    }
    cout << "----------------------------------------------------------------------------------------\n";
    cout << "Jumlah data: " << d.n << " | Kapasitas array dinamis: " << d.kapasitas << "\n";
}

// ============================================================================
// F5: PENCARIAN BUKU (Sub-string Judul Case-Insensitive & Binary Search Kode)
// ============================================================================
string keHurufKecil(const string& teks) {
    string hasil = teks;
    for (size_t i = 0; i < hasil.length(); ++i) {
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    }
    return hasil;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string kataKecil = keHurufKecil(kata);
    cout << "\n=== Hasil Pencarian Judul: \"" << kata << "\" ===\n";

    if (kataKecil.empty()) {
        cout << ">> Kata kunci pencarian tidak boleh kosong.\n";
        return;
    }

    int ditemukan = 0;
    cout << "----------------------------------------------------------------------------------------\n";
    cout << left
         << setw(9)  << "Kode"
         << setw(26) << "Judul"
         << setw(18) << "Penulis"
         << setw(14) << "Kategori"
         << setw(7)  << "Tahun"
         << setw(6)  << "Stok"
         << setw(8)  << "Pinjam" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    for (int i = 0; i < d.n; ++i) {
        string judulKecil = keHurufKecil(d.data[i].judul);
        if (judulKecil.find(kataKecil) != string::npos) {
            cout << left
                 << setw(9)  << d.data[i].kode
                 << setw(26) << d.data[i].judul.substr(0, 24)
                 << setw(18) << d.data[i].penulis.substr(0, 16)
                 << setw(14) << namaKategoriBuku(d.data[i].kategori)
                 << setw(7)  << d.data[i].tahun
                 << setw(6)  << d.data[i].stok
                 << setw(8)  << d.data[i].totalDipinjam << "\n";
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        cout << "Tidak ditemukan buku dengan judul yang mengandung \"" << kata << "\".\n";
    }
    cout << "----------------------------------------------------------------------------------------\n";
    cout << "Total cocok: " << ditemukan << " buku.\n";
}

int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) {
        return -1; // Basis 1: rentang pencarian habis, kode tidak ditemukan
    }

    int tengah = kiri + (kanan - kiri) / 2;

    if (arr[tengah].kode == kode) {
        return tengah; // Basis 2: kode ditemukan pada indeks tengah
    }
    if (arr[tengah].kode > kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode); // Rekursi ke paruh kiri
    }
    return binarySearchKode(arr, tengah + 1, kanan, kode);     // Rekursi ke paruh kanan
}

// ============================================================================
// F6: PENGURUTAN BUKU MANUAL (Tanpa std::sort, Menukar Record Buku Utuh)
// ============================================================================

// 1. Selection Sort berdasarkan kode buku menaik (A-Z)
void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int idxMin = i;
        for (int j = i + 1; j < d.n; ++j) {
            if (d.data[j].kode < d.data[idxMin].kode) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[idxMin];
            d.data[idxMin] = sementara;
        }
    }
}

// 2. Selection Sort berdasarkan judul buku menaik (case-insensitive, tie-breaker kode)
void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int idxMin = i;
        string judulMin = keHurufKecil(d.data[idxMin].judul);
        for (int j = i + 1; j < d.n; ++j) {
            string judulJ = keHurufKecil(d.data[j].judul);
            if (judulJ < judulMin || (judulJ == judulMin && d.data[j].kode < d.data[idxMin].kode)) {
                idxMin = j;
                judulMin = judulJ;
            }
        }
        if (idxMin != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[idxMin];
            d.data[idxMin] = sementara;
        }
    }
}

// 3. Selection Sort berdasarkan jumlah dipinjam menurun (terpopuler di atas, tie-breaker kode)
void urutkanDipinjam(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; ++i) {
        int idxMax = i;
        for (int j = i + 1; j < d.n; ++j) {
            if (d.data[j].totalDipinjam > d.data[idxMax].totalDipinjam ||
               (d.data[j].totalDipinjam == d.data[idxMax].totalDipinjam &&
                d.data[j].kode < d.data[idxMax].kode)) {
                idxMax = j;
            }
        }
        if (idxMax != i) {
            Buku sementara = d.data[i];
            d.data[i] = d.data[idxMax];
            d.data[idxMax] = sementara;
        }
    }
}
