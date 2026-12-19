# Tubes-Strukdat-Ecommerce

Tugas Besar Mata Kuliah **Struktur Data** (Kelas IF-49-09, Telkom University) — **Topik 24: Produk dan Kategori E-commerce**.

Program ini merupakan sistem manajemen katalog *e-commerce* berbasis C++ yang mengombinasikan dua struktur data:
1. **Multi Linked-List (MLL) Model MLL-02** (relasi *Many-to-Many* / N-N dengan *list* relasi terpisah) untuk mengelola hubungan antara `Produk` (Parent) dan `Kategori` (Child).
2. **Binary Search Tree (BST)** dengan *key* `idKategori` untuk mempercepat pencarian indeks kategori, penelusuran terurut (*traversal*), dan visualisasi struktur pohon.

---

## 👥 Identitas Kelompok
**Nama Kelompok:** Aku Cinta Gibran

| No | Nama Lengkap | NIM |
| :-: | :--- | :--- |
| 1 | Muhammad Affan Ramadhan | 103012500011 |
| 2 | Arfandika Syahputra | 103012500267 |

---

## 📁 Struktur File
* `produk_kategori.h` & `produk_kategori.cpp` — Implementasi ADT **Multi Linked-List (MLL-02)** (Doubly Linked List) untuk `Produk`, `Kategori`, dan `Relasi`.
* `BST.h` & `BST.cpp` — Implementasi ADT **Binary Search Tree (BST)** dengan *key* `idKategori`.
* `main.cpp` — Program utama dengan antarmuka menu interaktif berbasis konsol, visualisasi pohon BST, serta *dummy data* otomatis (6 kategori & 10 produk) untuk keperluan demo.
* `TUBES.cbp` — File konfigurasi project untuk **Code::Blocks**.

---

## ✨ Fitur Utama
### 1. Manajemen Katalog (MLL-02)
* Menambah data **Kategori** (`Insert Last`) dan **Produk** (`Insert First`).
* Validasi aturan bisnis: setiap produk baru wajib memiliki minimal 1 kategori (jika ID kategori belum ada, dapat dibuat langsung di tempat).
* Menghubungkan dan memutus relasi antara produk dan kategori (dengan proteksi agar kategori terakhir suatu produk tidak terhapus tanpa menghapus produknya).
* Menghapus data produk atau kategori beserta seluruh relasi terkait secara otomatis.
* Menampilkan tabel daftar **Produk beserta kategorinya** dan tabel **Kategori beserta produknya**.

### 2. Pengindeksan & Visualisasi Kategori (BST)
* Sinkronisasi otomatis (*insert* & *delete*) antara MLL dan BST setiap kali ada perubahan data kategori.
* Pencarian cepat kategori berdasarkan `idKategori` menggunakan `searchBST`.
* Traversal pohon lengkap: **In-Order**, **Pre-Order**, dan **Post-Order**.
* Visualisasi struktur cabang pohon BST langsung di terminal beserta statistik (*Key Minimum*, *Key Maksimum*, *Tinggi Pohon*, dan *Total Node*).

---

## 🛠️ Cara Menjalankan Program
### Menggunakan CodeBlocks
1. *Clone* atau unduh repository ini.
2. Buka file **`TUBES.cbp`** menggunakan Code::Blocks.
3. Klik **Build and Run (`F9`)**.

### Menggunakan Compiler GCC (Terminal / CMD)
```bash
g++ main.cpp produk_kategori.cpp BST.cpp -o tubes_ecommerce
./tubes_ecommerce
