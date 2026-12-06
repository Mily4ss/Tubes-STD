#include <iostream>
#include "parent.h"

using namespace std;

// ==================== OPERASI PARENT ====================

void initList(ListPanggung& L) {
    L.head = nullptr;
    L.tail = nullptr;
}

bool isEmpty(const ListPanggung& L) {
    return L.head == nullptr;
}

Panggung* createParent(const string& kode, const string& nama,
                       const string& lokasi, int kapasitas) {
    Panggung* p = new Panggung;
    p->kode = kode;
    p->nama = nama;
    p->lokasi = lokasi;
    p->kapasitas = kapasitas;
    p->childHead = nullptr;
    p->next = nullptr;
    return p;
}

Panggung* findParent(const ListPanggung& L, const string& kode) {
    Panggung* cur = L.head;
    while (cur != nullptr) {
        if (cur->kode == kode) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool insertParent(ListPanggung& L, Panggung* p) {
    if (findParent(L, p->kode) != nullptr) {
        return false;
    }
    if (isEmpty(L)) {
        L.head = p;
        L.tail = p;
    } else {
        L.tail->next = p;
        L.tail = p;
    }
    return true;
}

bool deleteParent(ListPanggung& L, const string& kode) {
    if (isEmpty(L)) {
        return false;
    }

    Panggung* prev = nullptr;
    Panggung* cur = L.head;

    while (cur != nullptr && cur->kode != kode) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == nullptr) {
        return false;
    }

    if (cur == L.head) {
        L.head = cur->next;
    } else {
        prev->next = cur->next;
    }

    if (cur == L.tail) {
        L.tail = prev;
    }

    hapusSemuaChild(cur->childHead);
    delete cur;
    return true;
}

void printParent(const ListPanggung& L) {
    if (isEmpty(L)) {
        cout << "Belum ada panggung yang terdaftar.\n";
        return;
    }

    int no = 1;
    for (Panggung* cur = L.head; cur != nullptr; cur = cur->next) {
        cout << no++ << ". [" << cur->kode << "] " << cur->nama
             << " | Lokasi: " << cur->lokasi
             << " | Kapasitas: " << cur->kapasitas << " orang\n";
    }
}

void printAll(const ListPanggung& L) {
    if (isEmpty(L)) {
        cout << "Data kosong.\n";
        return;
    }

    for (Panggung* cur = L.head; cur != nullptr; cur = cur->next) {
        cout << "[" << cur->kode << "] " << cur->nama
             << " (" << cur->lokasi << ", kapasitas " << cur->kapasitas << ")\n";
        printChild(cur);
    }
}

void freeList(ListPanggung& L) {
    Panggung* cur = L.head;
    while (cur != nullptr) {
        Panggung* next = cur->next;
        hapusSemuaChild(cur->childHead);
        delete cur;
        cur = next;
    }
    L.head = nullptr;
    L.tail = nullptr;
}

// ==================== OPERASI CHILD ====================

Child* createChild(const string& namaArtis, const string& waktuTampil, int durasi) {
    Child* c = new Child;
    c->namaArtis = namaArtis;
    c->waktuTampil = waktuTampil;
    c->durasi = durasi;
    c->next = nullptr;
    return c;
}

Child* findChild(Panggung* p, const string& namaArtis) {
    if (p == nullptr) return nullptr;

    Child* cur = p->childHead;
    while (cur != nullptr) {
        if (cur->namaArtis == namaArtis) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool insertChild(Panggung* p, Child* c) {
    if (p == nullptr || c == nullptr) return false;

    if (findChild(p, c->namaArtis) != nullptr) {
        return false;
    }

    if (p->childHead == nullptr) {
        p->childHead = c;
    } else {
        Child* cur = p->childHead;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = c;
    }
    return true;
}

bool deleteChild(Panggung* p, const string& namaArtis) {
    if (p == nullptr || p->childHead == nullptr) {
        return false;
    }

    Child* prev = nullptr;
    Child* cur = p->childHead;

    while (cur != nullptr && cur->namaArtis != namaArtis) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == nullptr) {
        return false;
    }

    if (cur == p->childHead) {
        p->childHead = cur->next;
    } else {
        prev->next = cur->next;
    }

    delete cur;
    return true;
}

void printChild(Panggung* p) {
    if (p == nullptr || p->childHead == nullptr) {
        cout << "    (belum ada penampilan)\n";
        return;
    }

    int no = 1;
    for (Child* cur = p->childHead; cur != nullptr; cur = cur->next) {
        cout << "    " << no++ << ". " << cur->namaArtis
             << " | Pukul: " << cur->waktuTampil
             << " | Durasi: " << cur->durasi << " menit\n";
    }
}

void hapusSemuaChild(Child*& head) {
    Child* cur = head;
    while (cur != nullptr) {
        Child* next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
}

// ==================== FITUR TAMBAHAN ====================

int hitungTotalDurasi(Panggung* p) {
    if (p == nullptr) return 0;

    int total = 0;
    for (Child* cur = p->childHead; cur != nullptr; cur = cur->next) {
        total += cur->durasi;
    }
    return total;
}

void cariArtisGlobal(const ListPanggung& L, const string& namaArtis) {
    bool ketemu = false;
    for (Panggung* p = L.head; p != nullptr; p = p->next) {
        Child* c = findChild(p, namaArtis);
        if (c != nullptr) {
            cout << "- Ditemukan di panggung [" << p->kode << "] " << p->nama
                 << " pukul " << c->waktuTampil << " (" << c->durasi << " menit)\n";
            ketemu = true;
        }
    }
    if (!ketemu) {
        cout << "Artis \"" << namaArtis << "\" tidak ditemukan di panggung manapun.\n";
    }
}
