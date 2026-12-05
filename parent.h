/*
 * parent_list.h
 * Parent List (Panggung Festival) - Tugas Besar Struktur Data
 * Studi kasus: Music Festival Lineup Management
 */

#ifndef PARENT_LIST_H
#define PARENT_LIST_H

#include <string>

using namespace std;

struct Child;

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

void initList(ListPanggung& L);
bool isEmpty(const ListPanggung& L);
Panggung* createParent(const string& kode, const string& nama, const string& lokasi, int kapasitas);
Panggung* findParent(const ListPanggung& L, const string& kode);
bool insertParent(ListPanggung& L, Panggung* p);
bool deleteParent(ListPanggung& L, const string& kode);
void printParent(const ListPanggung& L);
void printAll(const ListPanggung& L);
void freeList(ListPanggung& L);

void printChild(Panggung* p);
void hapusSemuaChild(Child*& head);

#endif // PARENT_LIST_H
