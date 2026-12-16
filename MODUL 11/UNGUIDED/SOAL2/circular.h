/* file : circularlist.h */
/* ADT circular singly linked list data mahasiswa */
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};
typedef mahasiswa infotype;

typedef struct ElmList *address;
struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
/* I.S. sembarang
   F.S. terbentuk list kosong (First = Nil) */

address alokasi(infotype x);
/* mengembalikan address elemen baru berisi info x, Nil jika gagal */

void dealokasi(address &P);
/* I.S. P terdefinisi
   F.S. memori P dikembalikan ke sistem */

void insertFirst(List &L, address P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen pertama list (list tetap circular) */

void insertAfter(List &L, address Prec, address P);
/* I.S. Prec elemen list, P sudah dialokasikan
   F.S. P disisipkan setelah Prec */

void insertLast(List &L, address P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. P menjadi elemen terakhir list (list tetap circular) */

void deleteFirst(List &L, address &P);
/* I.S. list tidak kosong
   F.S. P = elemen pertama yang dilepas dari list */

void deleteAfter(List &L, address Prec, address &P);
/* I.S. list tidak kosong, Prec elemen list
   F.S. P = Prec->next yang dilepas dari list */

void deleteLast(List &L, address &P);
/* I.S. list tidak kosong
   F.S. P = elemen terakhir yang dilepas dari list */

address findElm(List L, infotype x);
/* mencari elemen berdasarkan nim: mengembalikan elemen dengan
   info.nim == x.nim, Nil jika tidak ditemukan */

void printInfo(List L);
/* I.S. list mungkin kosong
   F.S. menampilkan seluruh info mahasiswa pada list */

#endif