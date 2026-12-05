#include <iostream>
#include "parent.h"

using namespace std;

void printChild(Panggung* p) {
    if (p->childHead == nullptr) {
        cout << "    (belum ada penampilan)\n";
    } else {
        cout << "    (daftar penampilan belum diimplementasi)\n";
    }
}

void hapusSemuaChild(Child*& head) {
    head = nullptr;
}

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
