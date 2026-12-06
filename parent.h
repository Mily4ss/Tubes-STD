#ifndef PARENT_LIST_H
#define PARENT_LIST_H
#include <string>

using namespace std;

struct Child {
    string namaArtis;
    string waktuTampil;
    int durasi;
    Child* next;
};

struct Panggung {
    string kode;
    string nama;
    string lokasi;
    int kapasitas;

    Child* childHead;
    Panggung* next;
};

struct ListPanggung {
    Panggung* head;
    Panggung* tail;
};

// Operasi Parent
void initList(ListPanggung& L);
bool isEmpty(const ListPanggung& L);
Panggung* createParent(const string& kode, const string& nama, const string& lokasi, int kapasitas);
Panggung* findParent(const ListPanggung& L, const string& kode);
bool insertParent(ListPanggung& L, Panggung* p);
bool deleteParent(ListPanggung& L, const string& kode);
void printParent(const ListPanggung& L);
void printAll(const ListPanggung& L);
void freeList(ListPanggung& L);

// Operasi Child
Child* createChild(const string& namaArtis, const string& waktuTampil, int durasi);
bool insertChild(Panggung* p, Child* c);
bool deleteChild(Panggung* p, const string& namaArtis);
Child* findChild(Panggung* p, const string& namaArtis);
void printChild(Panggung* p);
void hapusSemuaChild(Child*& head);

// Fitur Tambahan
int hitungTotalDurasi(Panggung* p);
void cariArtisGlobal(const ListPanggung& L, const string& namaArtis);

#endif // PARENT_LIST_H
