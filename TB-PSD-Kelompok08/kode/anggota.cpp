// anggota.cpp - Implementasi Modul Anggota (F2: Kelola Anggota & Array Dinamis)
#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

using namespace std;

// Fungsi internal untuk menggandakan kapasitas array dinamis anggota
static void perbesarKapasitas(DaftarAnggota& d) {
    int kapasitasBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Anggota* blokBaru = new Anggota[kapasitasBaru];

    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }

    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapasitasBaru;
}

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal <= 0 || kapasitasAwal > KAPASITAS_AWAL) {
        kapasitasAwal = KAPASITAS_AWAL;
    }
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

bool validFormatIdAnggota(const string& id) {
    if (id.length() != 6) return false;
    if (id[0] != 'A' || id[1] != 'G' || id[2] != '-') return false;
    for (int i = 3; i < 6; ++i) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }
    return true;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

const Anggota* cariAnggotaConst(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!validFormatIdAnggota(a.id)) return false;
    if (a.nama.empty() || a.prodi.empty()) return false;
    if (a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM) return false;
    if (cariAnggotaConst(d, a.id) != nullptr) return false; // Tolak ID ganda

    if (d.n == d.kapasitas) {
        perbesarKapasitas(d);
    }

    d.data[d.n] = a;
    d.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id, const Anggota& dataBaru) {
    Anggota* target = cariAnggota(d, id);
    if (target == nullptr) return false;
    if (dataBaru.nama.empty() || dataBaru.prodi.empty()) return false;

    target->nama  = dataBaru.nama;
    target->prodi = dataBaru.prodi;
    return true;
}

void tampilAnggota(const DaftarAnggota& d) {
    cout << "\n--------------------------------------------------------------------------\n";
    cout << left
         << setw(10) << "ID"
         << setw(28) << "Nama Anggota"
         << setw(24) << "Program Studi"
         << setw(12) << "Pinjam Aktif" << "\n";
    cout << "--------------------------------------------------------------------------\n";

    if (d.n == 0) {
        cout << "Belum ada data anggota terdaftar.\n";
    } else {
        for (int i = 0; i < d.n; ++i) {
            cout << left
                 << setw(10) << d.data[i].id
                 << setw(28) << d.data[i].nama.substr(0, 26)
                 << setw(24) << d.data[i].prodi.substr(0, 22)
                 << setw(12) << d.data[i].sedangPinjam << "\n";
        }
    }
    cout << "--------------------------------------------------------------------------\n";
    cout << "Jumlah anggota: " << d.n << " | Kapasitas array dinamis: " << d.kapasitas << "\n";
}
