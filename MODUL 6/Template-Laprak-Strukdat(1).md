# <h1 align="center">Laporan Praktikum Modul 6 - DOUBLY LINKED LIST (BAGIAN PERTAMA)</h1>
<p align="center">YUSUF HIBATULLAH - 109082500164</p>

## Dasar Teori
Doubly Linked List merupakan salah satu struktur data dinamis yang termasuk dalam jenis Linked List atau senarai berantai. Struktur data ini terdiri atas sekumpulan elemen yang disebut node, di mana setiap node saling terhubung melalui pointer. Berbeda dengan Singly Linked List yang hanya memiliki satu pointer penghubung, Doubly Linked List memiliki dua pointer, yaitu next yang menunjuk ke node berikutnya dan prev yang menunjuk ke node sebelumnya. Dengan adanya kedua pointer tersebut, proses penelusuran data dapat dilakukan dalam dua arah, yaitu dari awal ke akhir maupun dari akhir ke awal.

Setiap node pada Doubly Linked List umumnya terdiri atas tiga bagian utama, yaitu info, next, dan prev. Bagian info digunakan untuk menyimpan informasi atau data, sedangkan next dan prev digunakan untuk menghubungkan node dengan node lainnya. Selain itu, struktur ini menggunakan pointer First untuk menunjuk elemen pertama dan Last untuk menunjuk elemen terakhir. Pada kondisi list kosong, kedua pointer tersebut bernilai NULL. Sementara itu, pada list yang memiliki elemen, pointer prev pada node pertama dan pointer next pada node terakhir bernilai NULL.

Dalam implementasinya, Doubly Linked List memiliki beberapa operasi dasar, antara lain pembuatan list, penambahan elemen, pencarian elemen, penghapusan elemen, dan penampilan data. Operasi CreateList() digunakan untuk menginisialisasi list kosong, sedangkan alokasi() digunakan untuk membuat node baru dengan mengalokasikan memori secara dinamis. Operasi insertLast() berfungsi menambahkan elemen pada bagian akhir list dengan memperbarui hubungan pointer antar-node. Sementara itu, printInfo() digunakan untuk menampilkan seluruh informasi yang tersimpan di dalam list melalui proses penelusuran node.

Proses pencarian elemen pada Doubly Linked List dapat dilakukan menggunakan fungsi findElm(). Fungsi ini bekerja dengan menelusuri setiap node secara berurutan dan membandingkan informasi yang tersimpan dengan data yang dicari. Apabila data ditemukan, fungsi akan mengembalikan alamat node tersebut, sedangkan jika tidak ditemukan, fungsi akan mengembalikan nilai NULL. Metode pencarian ini termasuk Sequential Search dengan kompleksitas waktu O(n) pada kasus terburuk, karena jumlah node yang diperiksa bergantung pada banyaknya elemen dalam list.

Selain pencarian, Doubly Linked List juga mendukung operasi penghapusan elemen melalui prosedur deleteFirst(), deleteLast(), dan deleteAfter(). Prosedur deleteFirst() digunakan untuk melepaskan node pertama, deleteLast() untuk melepaskan node terakhir, sedangkan deleteAfter() digunakan untuk melepaskan node setelah node tertentu. Proses penghapusan dilakukan dengan memperbarui pointer next dan prev agar hubungan antar-node tetap terjaga. Setelah node dilepaskan dari list, memori yang digunakan dapat dibebaskan menggunakan prosedur dealokasi().

Keunggulan utama Doubly Linked List adalah kemampuannya melakukan penelusuran dua arah serta mempermudah proses penyisipan dan penghapusan elemen ketika alamat node yang diperlukan telah diketahui. Namun, struktur data ini juga memiliki kekurangan, yaitu membutuhkan memori lebih besar dibandingkan Singly Linked List karena setiap node menyimpan dua pointer. Selain itu, pengelolaan pointer harus dilakukan dengan teliti agar tidak terjadi kesalahan hubungan antar-node yang dapat menyebabkan kerusakan struktur list.

## Guided 

### 1. Doublylist.h

```C++

#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H

#include <string>
using namespace std;

struct barang {
    string kode;
    string nama;
    int tahun;
};

using infotype = barang;

struct elmlist;
using address = elmlist*;

struct elmlist {
    infotype info;
    address prev;
    address next;
};

struct list {
    address first;
    address last;
};

void CreateList(list &L);
address alokasi(const infotype &x);
void dealokasi(address &P);
void insertFirst(list &L, address P);
void insertLast(list &L, address P);
void insertAfter(list &L, address R, address P);
void insertBefore(list &L, address R, address P);
void printInfo(const list &L);
address findElm(const list &L, const string &kode);
void deleteFirst(list &L, address &P);
void deleteLast(list &L, address &P);
void deleteAfter(list &L, address Prec, address &P);
void deleteBefore(list &L, address Succ, address &P);

#endif

```

### 2. Doublylist.cpp

```C++
#include <iostream>
#include <iomanip>
#include "Doublylist.h"
using namespace std;

void CreateList(list &L) {
    L.first = nullptr;
    L.last = nullptr;
}

address alokasi(const infotype &x) {
    address P = new elmlist;
    P->info = x;
    P->prev = nullptr;
    P->next = nullptr;
    return P;
}

void dealokasi(address &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

void insertFirst(list &L, address P) {
    if (!P) return;
    P->prev = nullptr;
    P->next = L.first;
    if (L.first) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertLast(list &L, address P) {
    if (!P) return;
    P->next = nullptr;
    P->prev = L.last;
    if (L.last) L.last->next = P;
    else L.first = P;
    L.last = P;
}

// Menyisipkan P tepat setelah R.
void insertAfter(list &L, address R, address P) {
    if (!R || !P) return;
    P->prev = R;
    P->next = R->next;
    if (R->next) R->next->prev = P;
    else L.last = P;
    R->next = P;
}

// Menyisipkan P tepat sebelum R.
void insertBefore(list &L, address R, address P) {
    if (!R || !P) return;
    P->next = R;
    P->prev = R->prev;
    if (R->prev) R->prev->next = P;
    else L.first = P;
    R->prev = P;
}

void printInfo(const list &L) {
    address P = L.first;
    if (!P) {
        cout << "List kosong.\n";
        return;
    }

    cout << "+------+----------+------+\n";
    cout << "| Kode | Nama     | Tahun |\n";
    cout << "+------+----------+------+\n";
    while (P) {
        cout << "| " << left << setw(6) << P->info.kode
             << "| " << setw(10) << P->info.nama
             << "| " << setw(5) << P->info.tahun << "|\n";
        P = P->next;
    }
    cout << "+------+----------+------+\n";
}

address findElm(const list &L, const string &kode) {
    address P = L.first;
    while (P) {
        if (P->info.kode == kode) return P;
        P = P->next;
    }
    return nullptr;
}

void deleteFirst(list &L, address &P) {
    if (!L.first) {
        P = nullptr;
        return;
    }
    P = L.first;
    L.first = P->next;
    if (L.first) L.first->prev = nullptr;
    else L.last = nullptr;
    P->prev = P->next = nullptr;
}

void deleteLast(list &L, address &P) {
    if (!L.last) {
        P = nullptr;
        return;
    }
    P = L.last;
    L.last = P->prev;
    if (L.last) L.last->next = nullptr;
    else L.first = nullptr;
    P->prev = P->next = nullptr;
}

// Menghapus node tepat setelah prec.
void deleteAfter(list &L, address prec, address &P) {
    P = nullptr;
    if (!prec || !prec->next) return;
    P = prec->next;
    prec->next = P->next;
    if (P->next) P->next->prev = prec;
    else L.last = prec;
    P->prev = P->next = nullptr;
}

// Menghapus node tepat sebelum succ.
void deleteBefore(list &L, address succ, address &P) {
    P = nullptr;
    if (!succ || !succ->prev) return;
    P = succ->prev;
    succ->prev = P->prev;
    if (P->prev) P->prev->next = succ;
    else L.first = succ;
    P->prev = P->next = nullptr;
}

```

### 3. main.cpp

```C++
#include <iostream>
#include "Doublylist.h"
using namespace std;

void tampilkanJudul(const string &judul) {
    cout << "\n========================================\n";
    cout << judul << "\n";
    cout << "========================================\n";
}

int main() {
    list L;
    CreateList(L);

    infotype barang1 = {"B001", "Laptop", 2020};
    infotype barang2 = {"B002", "Monitor", 2022};
    infotype barang3 = {"B003", "Keyboard", 2023};
    infotype barang4 = {"B004", "Mouse", 2024};

    address P = nullptr;
    address posisi = nullptr;

    cout << "DEMONSTRASI OPERASI DOUBLY LINKED LIST\n";
    cout << "Data yang digunakan: B001, B002, B003, dan B004\n";

    tampilkanJudul("[1] INSERT FIRST");
    cout << "Menambahkan B002 di awal list.\n";
    insertFirst(L, alokasi(barang2));
    printInfo(L);

    tampilkanJudul("[2] INSERT LAST");
    cout << "Menambahkan B004 di akhir list.\n";
    insertLast(L, alokasi(barang4));
    printInfo(L);

    tampilkanJudul("[3] INSERT AFTER");
    cout << "Menambahkan B003 setelah B002.\n";
    posisi = findElm(L, "B002");
    if (posisi != nullptr) {
        insertAfter(L, posisi, alokasi(barang3));
    }
    printInfo(L);

    tampilkanJudul("[4] INSERT BEFORE");
    cout << "Menambahkan B001 sebelum B002.\n";
    posisi = findElm(L, "B002");
    if (posisi != nullptr) {
        insertBefore(L, posisi, alokasi(barang1));
    }
    printInfo(L);

    tampilkanJudul("[5] FIND ELEMENT");
    cout << "Mencari barang dengan kode B003.\n";
    posisi = findElm(L, "B003");
    if (posisi != nullptr) {
        cout << "Data ditemukan:\n";
        cout << " - Kode  : " << posisi->info.kode << '\n';
        cout << " - Nama  : " << posisi->info.nama << '\n';
        cout << " - Tahun : " << posisi->info.tahun << '\n';
    } else {
        cout << "Data tidak ditemukan.\n";
    }

    tampilkanJudul("[6] DELETE AFTER");
    cout << "Menghapus node setelah B002 (B003).\n";
    posisi = findElm(L, "B002");
    deleteAfter(L, posisi, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "Tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("[7] DELETE BEFORE");
    cout << "Menghapus node sebelum B004 (B002).\n";
    posisi = findElm(L, "B004");
    deleteBefore(L, posisi, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "Tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("[8] DELETE FIRST");
    cout << "Menghapus node pertama.\n";
    deleteFirst(L, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "List kosong, tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("[9] DELETE LAST");
    cout << "Menghapus node terakhir.\n";
    deleteLast(L, P);
    if (P != nullptr) {
        cout << "Node yang dihapus: " << P->info.kode << '\n';
        dealokasi(P);
    } else {
        cout << "List kosong, tidak ada node yang dapat dihapus.\n";
    }
    printInfo(L);

    tampilkanJudul("SELESAI");
    cout << "Kondisi list: "
         << (L.first == nullptr && L.last == nullptr
             ? "kosong.\n" : "masih berisi data.\n");

    return 0;
}

```
Program ini merupakan implementasi struktur data Doubly Linked List menggunakan bahasa C++ untuk mengelola data barang yang terdiri dari kode, nama, dan tahun. Setiap node memiliki dua pointer, yaitu prev untuk menunjuk node sebelumnya dan next untuk menunjuk node berikutnya. Program menyediakan berbagai operasi, seperti penambahan data di awal (insertFirst), akhir (insertLast), setelah (insertAfter), dan sebelum (insertBefore) node tertentu. Selain itu, terdapat fungsi pencarian data (findElm), penghapusan node (deleteFirst, deleteLast, deleteAfter, dan deleteBefore), serta penampilan seluruh data (printInfo). Program juga menggunakan fungsi alokasi dan dealokasi untuk mengelola memori secara dinamis. Melalui program ini, pengguna dapat memahami cara kerja penambahan, pencarian, dan penghapusan data pada Doubly Linked List secara terstruktur.

## Unguided 

### 1. Buatlah implementasi ADT Doubly Linked list pada file “Doublylist.cpp” dan coba hasil implementasi ADT pada file “main.cpp"

#### Doublylist.h
```C++
#ifndef DOUBLYLIST_H
#define DOUBLYLIST_H

#include <iostream>
#include <string>
using namespace std;

typedef struct {
    string nopol;
    string warna;
    int thnbuat;
} kendaraan;

typedef kendaraan infotype;

typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
    address prev;
};

struct List {
    address First;
    address Last;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void printInfo(List L);
void insertLast(List &L, address P);

#endif

```

#### Doublylist.cpp
```C++
#include "Doublylist.h"

void CreateList(List &L) {
    L.First = NULL;
    L.Last = NULL;
}

address alokasi(infotype x) {
    address P = new ElmList;

    P->info = x;
    P->next = NULL;
    P->prev = NULL;

    return P;
}

void dealokasi(address &P) {
    delete P;
    P = NULL;
}

void insertLast(List &L, address P) {
    if (L.First == NULL) {
        L.First = P;
        L.Last = P;
    } else {
        P->prev = L.Last;
        L.Last->next = P;
        L.Last = P;
    }
}

void printInfo(List L) {
    address P = L.Last;

    while (P != NULL) {
        cout << "no polisi : " << P->info.nopol << endl;
        cout << "warna     : " << P->info.warna << endl;
        cout << "tahun     : " << P->info.thnbuat << endl;

        P = P->prev;
    }
}

```

#### main.cpp
```C++
#include "Doublylist.h"

int main() {
    List L;
    infotype x;
    address P;

    CreateList(L);

    for (int i = 0; i < 4; i++) {
        cout << "masukkan nomor polisi: ";
        cin >> x.nopol;

        cout << "masukkan warna kendaraan: ";
        cin >> x.warna;

        cout << "masukkan tahun kendaraan: ";
        cin >> x.thnbuat;

        P = alokasi(x);
        insertLast(L, P);

        cout << endl;
    }

    cout << "DATA LIST 1" << endl;
    printInfo(L);

    return 0;
}

```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

contoh :
![Screenshot Output Unguided 1_1](https://github.com/DhimazHafizh/2311102151_Muhammad-Dhimas-Hafizh-Fathurrahman/blob/main/Pertemuan1_Modul1/Output-Unguided1-1.png)

##### Output 2
![Screenshot Output Unguided 1_2](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

penjelasan unguided 1 

### 2. (isi dengan soal unguided 2)

```C++
source code unguided 2
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

contoh :
![Screenshot Output Unguided 2_1](https://github.com/DhimazHafizh/2311102151_Muhammad-Dhimas-Hafizh-Fathurrahman/blob/main/Pertemuan1_Modul1/Output-Unguided2-1.png)

##### Output 2
![Screenshot Output Unguided 2_2](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

penjelasan unguided 2

### 3. (isi dengan soal unguided 3)

```C++
source code unguided 3
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

contoh :
![Screenshot Output Unguided 3_1](https://github.com/DhimazHafizh/2311102151_Muhammad-Dhimas-Hafizh-Fathurrahman/blob/main/Pertemuan1_Modul1/Output-Unguided3-1.png)

##### Output 2
![Screenshot Output Unguided 3_2](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

penjelasan unguided 3

## Kesimpulan
...

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
