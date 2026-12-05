#include <iostream>
#include <string>
#include <limits>
#include "parent.h"

using namespace std;

string bacaString(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int bacaInt(const string& prompt) {
    while (true) {
        cout << prompt;
        int x;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Input harus berupa angka. Coba lagi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void tambahPanggung(ListPanggung& L) {
    string kode = bacaString("Kode panggung   : ");
    if (kode.empty()) {
        cout << "Kode tidak boleh kosong.\n";
        return;
    }
    string nama = bacaString("Nama panggung   : ");
    string lokasi = bacaString("Lokasi           : ");
    int kapasitas = bacaInt("Kapasitas (org) : ");
    if (kapasitas <= 0) {
        cout << "Kapasitas harus lebih dari 0.\n";
        return;
    }

    Panggung* p = createParent(kode, nama, lokasi, kapasitas);
    if (insertParent(L, p)) {
        cout << "Panggung berhasil ditambahkan.\n";
    } else {
        cout << "Kode " << kode << " sudah dipakai. Panggung tidak ditambahkan.\n";
        delete p;
    }
}

void cariPanggung(const ListPanggung& L) {
    if (isEmpty(L)) {
        cout << "Data kosong.\n";
        return;
    }
    string kode = bacaString("Masukkan kode panggung: ");
    Panggung* p = findParent(L, kode);
    if (p == nullptr) {
        cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "Ditemukan:\n";
    cout << "  Kode      : " << p->kode << "\n";
    cout << "  Nama      : " << p->nama << "\n";
    cout << "  Lokasi    : " << p->lokasi << "\n";
    cout << "  Kapasitas : " << p->kapasitas << " orang\n";
}

void hapusPanggung(ListPanggung& L) {
    if (isEmpty(L)) {
        cout << "Data kosong, tidak ada yang bisa dihapus.\n";
        return;
    }
    string kode = bacaString("Kode panggung yang dihapus: ");
    if (deleteParent(L, kode)) {
        cout << "Panggung " << kode << " dan seluruh penampilannya berhasil dihapus.\n";
    } else {
        cout << "Panggung dengan kode " << kode << " tidak ditemukan.\n";
    }
}

void tampilkanMenu() {
    cout << "\n===== MUSIC FESTIVAL LINEUP =====\n";
    cout << "1. Tambah panggung\n";
    cout << "2. Tampilkan daftar panggung\n";
    cout << "3. Cari panggung\n";
    cout << "4. Hapus panggung\n";
    cout << "5. Tampilkan seluruh data (panggung + penampilan)\n";
    cout << "0. Keluar\n";
}

int main() {
    ListPanggung L;
    initList(L);

    int pilihan;
    do {
        tampilkanMenu();
        pilihan = bacaInt("Pilih menu: ");

        switch (pilihan) {
            case 1: tambahPanggung(L); break;
            case 2: printParent(L); break;
            case 3: cariPanggung(L); break;
            case 4: hapusPanggung(L); break;
            case 5: printAll(L); break;
            case 0: cout << "Program selesai.\n"; break;
            default: cout << "Menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    freeList(L);
    return 0;
}
