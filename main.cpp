#include <iostream>
#include "parent.h"

using namespace std;

int main() {
    ListPanggung L;
    initList(L);

    int pilihan;
    string kode, nama, lokasi, namaArtis, waktuTampil;
    int kapasitas, durasi;

    do {
        cout << "\n===== MUSIC FESTIVAL LINEUP =====\n";
        cout << "1.  Tambah panggung\n";
        cout << "2.  Tampilkan daftar panggung\n";
        cout << "3.  Cari panggung\n";
        cout << "4.  Hapus panggung\n";
        cout << "5.  Tambah penampilan ke panggung\n";
        cout << "6.  Tampilkan penampilan di suatu panggung\n";
        cout << "7.  Cari penampilan di suatu panggung\n";
        cout << "8.  Hapus penampilan dari suatu panggung\n";
        cout << "9.  Tampilkan seluruh data (panggung + penampilan)\n";
        cout << "10. Hitung total durasi panggung\n";
        cout << "11. Cari artis di semua panggung\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                cout << "Kode panggung   : ";
                getline(cin, kode);
                if (kode == "") {
                    cout << "Kode tidak boleh kosong.\n";
                    break;
                }
                cout << "Nama panggung   : ";
                getline(cin, nama);
                cout << "Lokasi          : ";
                getline(cin, lokasi);
                cout << "Kapasitas (org) : ";
                cin >> kapasitas;
                cin.ignore();

                if (kapasitas <= 0) {
                    cout << "Kapasitas harus lebih dari 0.\n";
                    break;
                }

                Panggung* p = createParent(kode, nama, lokasi, kapasitas);
                if (insertParent(L, p)) {
                    cout << "Panggung berhasil ditambahkan.\n";
                } else {
                    cout << "Kode " << kode << " sudah dipakai. Panggung tidak ditambahkan.\n";
                    delete p;
                }
                break;
            }

            case 2: {
                printParent(L);
                break;
            }

            case 3: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan kode panggung: ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                } else {
                    cout << "Ditemukan:\n";
                    cout << "  Kode      : " << p->kode << "\n";
                    cout << "  Nama      : " << p->nama << "\n";
                    cout << "  Lokasi    : " << p->lokasi << "\n";
                    cout << "  Kapasitas : " << p->kapasitas << " orang\n";
                }
                break;
            }

            case 4: {
                if (isEmpty(L)) {
                    cout << "Data kosong, tidak ada yang bisa dihapus.\n";
                    break;
                }
                cout << "Kode panggung yang dihapus: ";
                getline(cin, kode);
                if (deleteParent(L, kode)) {
                    cout << "Panggung " << kode << " dan seluruh penampilannya berhasil dihapus.\n";
                } else {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                }
                break;
            }

            case 5: {
                if (isEmpty(L)) {
                    cout << "Belum ada panggung. Tambahkan panggung terlebih dahulu.\n";
                    break;
                }
                cout << "Masukkan kode panggung tujuan : ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                    break;
                }

                cout << "Nama artis                    : ";
                getline(cin, namaArtis);
                if (namaArtis == "") {
                    cout << "Nama artis tidak boleh kosong.\n";
                    break;
                }
                cout << "Waktu tampil (misal 20:00)    : ";
                getline(cin, waktuTampil);
                cout << "Durasi tampil (menit)         : ";
                cin >> durasi;
                cin.ignore();

                if (durasi <= 0) {
                    cout << "Durasi harus lebih dari 0 menit.\n";
                    break;
                }

                Child* c = createChild(namaArtis, waktuTampil, durasi);
                if (insertChild(p, c)) {
                    cout << "Penampilan berhasil ditambahkan ke panggung " << p->nama << ".\n";
                } else {
                    cout << "Artis " << namaArtis << " sudah terdaftar di panggung ini.\n";
                    delete c;
                }
                break;
            }

            case 6: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan kode panggung: ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                } else {
                    cout << "Lineup Panggung [" << p->kode << "] " << p->nama << ":\n";
                    printChild(p);
                }
                break;
            }

            case 7: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan kode panggung : ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                    break;
                }

                cout << "Masukkan nama artis    : ";
                getline(cin, namaArtis);
                Child* c = findChild(p, namaArtis);
                if (c == nullptr) {
                    cout << "Artis " << namaArtis << " tidak ditemukan di panggung " << p->nama << ".\n";
                } else {
                    cout << "Ditemukan di [" << p->kode << "] " << p->nama << ":\n";
                    cout << "  Artis  : " << c->namaArtis << "\n";
                    cout << "  Waktu  : " << c->waktuTampil << "\n";
                    cout << "  Durasi : " << c->durasi << " menit\n";
                }
                break;
            }

            case 8: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan kode panggung           : ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                    break;
                }

                cout << "Masukkan nama artis yang dihapus : ";
                getline(cin, namaArtis);
                if (deleteChild(p, namaArtis)) {
                    cout << "Penampilan " << namaArtis << " berhasil dihapus dari panggung " << p->nama << ".\n";
                } else {
                    cout << "Artis " << namaArtis << " tidak ditemukan di panggung tersebut.\n";
                }
                break;
            }

            case 9: {
                printAll(L);
                break;
            }

            case 10: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan kode panggung: ";
                getline(cin, kode);
                Panggung* p = findParent(L, kode);
                if (p == nullptr) {
                    cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
                } else {
                    cout << "Total durasi penampilan di [" << p->kode << "] " << p->nama
                         << ": " << hitungTotalDurasi(p) << " menit\n";
                }
                break;
            }

            case 11: {
                if (isEmpty(L)) {
                    cout << "Data kosong.\n";
                    break;
                }
                cout << "Masukkan nama artis yang dicari: ";
                getline(cin, namaArtis);
                cariArtisGlobal(L, namaArtis);
                break;
            }

            case 0: {
                cout << "Program selesai.\n";
                break;
            }

            default: {
                cout << "Menu tidak tersedia.\n";
                break;
            }
        }
    } while (pilihan != 0);

    freeList(L);
    return 0;
}
