# Panduan Kontribusi — Tubes-STD

Repo ini dikerjakan **2 orang**. Tujuannya: tidak ada perubahan yang saling menimpa, dan `main` selalu berisi kode yang bisa di-build.

---

## 1. Prasyarat

- **Git** — cek dengan `git --version`
- **Code::Blocks + MinGW** (pakai installer yang ada MinGW-nya)
- Sudah diundang sebagai **collaborator** repo ini

Set identitas Git sekali saja:

```bash
git config --global user.name "Nama Kamu"
git config --global user.email "email@kamu.com"
```

---

## 2. Setup awal (sekali saja)

```bash
git clone https://github.com/Mily4ss/Tubes-STD.git
cd Tubes-STD
```

Buka `Tubes-STD.cbp` di Code::Blocks, lalu tekan **F9** untuk build & run.

> Jangan buat project Code::Blocks baru. Selalu pakai `Tubes-STD.cbp` yang sudah ada supaya struktur project sama di kedua komputer.

---

## 3. Alur kerja harian

**Selalu mulai dari `main` yang terbaru:**

```bash
git checkout main
git pull origin main
```

**Buat branch untuk tugasmu:**

```bash
git checkout -b fitur-child-penampilan
```

Nama branch yang disarankan: `fitur-...`, `fix-...`, `refactor-...`.

**Kerjakan di Code::Blocks**, build **(F9)** sampai tidak error. Setelah selesai:

```bash
git status                 # cek file yang berubah
git add child.cpp child.h  # tambahkan file yang relevan
git commit -m "feat: tambah fitur tambah penampilan"
git push origin fitur-child-penampilan
```

**Buka Pull Request di GitHub:**

1. Buka repo → tab **Pull requests** → **New pull request**
2. Pilih branch kamu → **Create pull request**
3. Isi judul & deskripsi singkat (apa yang diubah dan kenapa)
4. Minta partner **review** → setelah oke, **Merge pull request**
5. Klik **Delete branch**, lalu di komputer:

```bash
git checkout main
git pull origin main
```

---

## 4. Aturan penting

- **Jangan push langsung ke `main`.** Semua perubahan lewat branch + Pull Request.
- **`git pull origin main` sebelum mulai kerja** — ini penyebab konflik paling sering.
- **Commit kecil dan sering**, bukan satu commit raksasa di akhir.
- **Satu branch = satu tugas.**
- **Jangan commit hasil build:** `bin/`, `obj/`, `*.exe`, `*.layout`, `*.depend`. Semua sudah masuk `.gitignore` — jangan dihapus.
- **Komunikasikan file yang sedang dipegang.** Contoh: "aku lagi ubah `main.cpp` ya."

### Soal `parent.h`

`parent.h` dipakai berdua, jadi paling rawan konflik. Sebelum kerja paralel:

1. Sepakati dulu nama struct, fungsi, dan signature untuk child (`child.h`).
2. **Satu orang** menulis deklarasi tersebut di `parent.h` (atau `child.h`) dan commit.
3. Baru kalian kerja di file masing-masing.

Kalau dua orang mengubah baris yang sama di `parent.h` → merge conflict.

---

## 5. Kalau terjadi merge conflict

Biasanya muncul saat `git pull` atau saat merge PR:

```
CONFLICT (content): Merge conflict in parent.cpp
```

1. Buka file yang konflik. Akan ada penanda:

```
<<<<<<< HEAD
kode versi kamu
=======
kode versi partner
>>>>>>> origin/main
```

2. Edit manual: pilih/gabungkan yang benar, lalu **hapus semua penanda** `<<<<<<<`, `=======`, `>>>>>>>`.
3. Build ulang, pastikan tidak error.
4. Simpan dan lanjutkan:

```bash
git add parent.cpp
git commit -m "fix: resolve conflict di parent.cpp"
git push
```

Di VS Code, konflik bisa diselesaikan lewat tombol **Accept Current / Incoming / Both**.

---

## 6. Checklist sebelum membuat Pull Request

- [ ] Sudah `git pull origin main` dan tidak ada konflik
- [ ] Program **build tanpa error** di Code::Blocks (F9)
- [ ] Fitur yang dikerjakan sudah dites manual (input valid & tidak valid)
- [ ] Tidak ada file build (`bin/`, `obj/`, `.exe`) yang ikut ter-commit
- [ ] Judul & deskripsi PR jelas

---

## 7. Pembagian kerja yang disarankan

| Fokus | File utama |
|---|---|
| Child list: tambah/hapus/tampil penampilan | `child.h`, `child.cpp` (baru) |
| Menu, validasi input, integrasi tampilan | `main.cpp` |
| Interface parent–child (disepakati dulu) | `parent.h` |
| Laporan & dokumentasi | `README.md`, `CONTRIBUTING.md` |

> Catatan: `hapusSemuaChild()` di `parent.cpp` masih stub (`head = nullptr`). Saat child list diimplementasikan, ubah agar benar-benar `delete` setiap node — kalau tidak, memori bocor.
