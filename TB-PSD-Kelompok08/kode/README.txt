# SiPus: Sistem Peminjaman Perpustakaan Mini
**Tugas Besar UAS Pemrograman & Struktur Data (Kelas E)**  
Program Studi Teknologi Informasi, Fakultas Teknik, Universitas Udayana — 2026

---

## Identitas Kelompok 08
* **Joy Yabes** — 260530911090
* **Noel Tavaota Raya Duha** — 260530911121
* **Repositori GitHub:** https://github.com/joyyabes/TB-PSD-Kelompok08.git

---

## Deskripsi Program
**SiPus** adalah aplikasi konsol berbasis menu yang ditulis dalam bahasa **C++17** untuk membantu petugas perpustakaan program studi mencatat sirkulasi peminjaman buku, memantau ketersediaan eksemplar, menghitung keterlambatan pengembalian, serta menyusun rekapitulasi minat baca per kategori. 

Program ini dibangun sepenuhnya menggunakan **pengelolaan memori dinamis manual** (`new[]` / `delete[]`) tanpa menggunakan pustaka kontainer standar (`std::vector`, `std::list`, `std::map`, maupun `std::sort`).

---

## Konsep Struktur Data yang Diterapkan
* **Array of Struct Dinamis:** Menggunakan struct pembungkus (`DaftarBuku`, `DaftarAnggota`, `DaftarTransaksi`) dengan kapasitas awal `4` yang otomatis menggandakan kapasitas (`2x`) saat penuh.
* **Nested Struct (Struct Bersarang):** Struct `Tanggal` digunakan di dalam struct `Transaksi` untuk mencatat tanggal pinjam dan tanggal kembali.
* **Pointer & Reference:** Digunakan untuk memodifikasi stok buku, jumlah pinjaman aktif anggota, dan parameter keluaran perhitungan denda secara langsung.
* **Algoritma Rekursif:** Diterapkan pada pencarian biner kode buku (`binarySearchKode`) serta perhitungan total denda & penelusuran riwayat transaksi (`totalDendaRekursif`).
* **Array 2 Dimensi:** `int rekap[5][12]` untuk laporan rekapitulasi peminjaman per kategori dan bulan.

---

## Aturan Bisnis Sistem
* **Format Identitas Unik:** Kode buku wajib berformat `BK-xxx` dan ID anggota wajib berformat `AG-xxx` (tidak boleh duplikat).
* **Batas Peminjaman:** Maksimal **3 buku** dipinjam secara bersamaan per anggota (`MAKS_PINJAM = 3`).
* **Durasi & Denda:** Lama peminjaman standar **7 hari** (`LAMA_PINJAM = 7`), keterlambatan dikenakan denda **Rp1.000/hari** (`DENDA_HARIAN = 1000`).
* **Proteksi Data:** Buku yang masih dalam status dipinjam tidak dapat dihapus dari sistem.

---

## Struktur Berkas Program
* `sipus.h` — Definisi konstanta global, struct entitas, pembungkus array dinamis, dan prototipe fungsi F1–F8.
* `buku.cpp` — Implementasi modul Kelola Buku (F1), Pencarian Judul & Binary Search Rekursif (F5), dan Pengurutan Manual (F6).
* `anggota.cpp` — Implementasi modul Kelola Anggota & validasi format `AG-xxx` (F2).
* `transaksi.cpp` — Implementasi modul Peminjaman (F3), Pengembalian & Denda (F4), Rekap 2D (F7), serta Riwayat & Denda Rekursif (F8).
* `main.cpp` — Program utama berbasis menu interaktif dan pembersihan memori heap (`bebaskan`).

---

## Cara Menjalankan Program
1. Pastikan compiler C++17 (`g++` / MinGW) sudah terinstal.
2. Buka terminal dan masuk ke folder kode sumber:
   ```bash
   cd kode
   ```
3. Compile seluruh berkas sumber menjadi satu program eksekusi:
   ```bash
   g++ -std=c++17 main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus
   ```
4. Jalankan program:
   * **Windows:** `sipus.exe` atau `./sipus`
   * **Linux / macOS:** `./sipus`
