#ifndef PAJAK_H_INCLUDED
#define PAJAK_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;


struct InfoPemilik {
    string nik;
    string nama;
    string alamat;
};
struct InfoKendaraan {
    string plat;
    string jenis;
    int tahun;
    long long pajak;
};
struct ElmKendaraan;
struct ElmPemilik;

typedef ElmKendaraan* adrKendaraan;
typedef ElmPemilik* adrPemilik;


struct ElmKendaraan {
    InfoKendaraan info;
    adrKendaraan next;
};
struct ElmPemilik {
    InfoPemilik info;
    adrPemilik next;
    adrPemilik prev;
    adrKendaraan firstKendaraan;
};
struct ListPemilik {
    adrPemilik first;
    adrPemilik last;
};

void createList(ListPemilik &L);
adrPemilik createParent(string nik, string nama, string alamat);
void insertParent(ListPemilik &L, adrPemilik p);
void deleteParent(ListPemilik &L, string nik);
adrPemilik findParent(ListPemilik L, string nik);
void printParent(ListPemilik L);
adrKendaraan createChild(string plat, string jenis, int tahun, long long pajak);
void insertChild(adrPemilik parent, adrKendaraan k);
void deleteChild(adrPemilik parent, string plat);
adrKendaraan findChild(adrPemilik parent, string plat);
void printChild(adrPemilik parent);
void printAll(ListPemilik L);
int hitungJumlahKendaraan(adrPemilik parent);
long long hitungTotalPajak(adrPemilik parent);

#endif // PAJAK_H_INCLUDED
