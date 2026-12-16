# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST DAN CIRCULAR LINKED LIST</h1>
<p align="center">YUSUF HIBATULLAH - 109082500164</p>

## Dasar Teori
Multi Linked List (MLL) adalah struktur data linked list bertingkat yang terdiri atas list induk dan list anak. Setiap node induk memiliki data dan pointer yang menghubungkannya dengan node induk lain, serta sebuah list anak yang menyimpan data yang berhubungan dengan induk tersebut [1]. Struktur seperti ini cocok digunakan untuk merepresentasikan hubungan kategori dan anggota, misalnya kategori makanan dan daftar menu di dalamnya.

Pada implementasi Modul 11, list induk dan list anak menggunakan doubly linked list. Setiap node memiliki pointer `next` dan `prev`, sehingga node dapat ditelusuri dari depan maupun belakang. List induk menyimpan `first` dan `last`, sedangkan setiap node parent memiliki list anaknya sendiri. Operasi insert dapat dilakukan di awal, akhir, atau setelah node tertentu. Operasi delete pada node parent juga harus menghapus seluruh child yang dimilikinya agar tidak terjadi kebocoran memori [1], [2].

Circular Singly Linked List adalah linked list yang node terakhirnya menunjuk kembali ke node pertama. Berbeda dari linked list biasa yang berakhir pada `NULL`, circular list tidak memiliki pointer akhir bernilai `NULL` selama list tidak kosong. Karena itu, traversal harus berhenti ketika pointer kembali ke `First`. Operasi insert dan delete juga harus menjaga hubungan circular tersebut, termasuk pada kondisi list kosong dan list yang hanya memiliki satu node [1].

### A. Multi Linked List<br/>
MLL mempunyai dua tingkat node. Node parent menyimpan informasi induk dan list child, sedangkan node child menyimpan informasi anggota. Fungsi pencarian dapat dilakukan pada list induk maupun dengan menelusuri setiap list anak. Fungsi update mengubah isi node yang ditemukan tanpa mengubah hubungan pointer.

### B. Circular Singly Linked List<br/>
Circular list mahasiswa menyimpan nama, NIM, jenis kelamin, dan IPK. Penyisipan `insertFirst`, `insertAfter`, dan `insertLast` menjaga agar node terakhir selalu kembali ke `First`. Penghapusan `deleteFirst`, `deleteAfter`, dan `deleteLast` melepas node dari lingkaran sebelum node didealokasi.

## Guided

### 1. mll.h

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

File `mll.h` mendefinisikan dua jenis data utama, yaitu `DataMakanan` untuk menyimpan ID, nama, dan harga makanan serta `KategoriMakanan` untuk menyimpan ID dan nama kategori. Tipe `NodeParent` dan `NodeChild` digunakan sebagai pointer ke node parent dan child. Node child mempunyai pointer `next` dan `prev`, sedangkan node parent selain mempunyai kedua pointer tersebut juga mempunyai `L_Anak` yang berisi list child.

File header ini juga mendeklarasikan operasi pemeriksaan list kosong, pembuatan list, alokasi dan dealokasi, operasi insert dan delete parent maupun child, pencarian berdasarkan ID, update data, pencetakan struktur, serta penghapusan seluruh list. Pemisahan deklarasi dan implementasi membuat program lebih terorganisasi karena `main.cpp` hanya perlu memanggil fungsi ADT yang tersedia.

### 2. mll.cpp

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

File `mll.cpp` berisi implementasi seluruh fungsi ADT Multi Linked List. Fungsi `isEmptyInduk()` dan `isEmptyAnak()` memeriksa apakah pointer `first` bernilai `NULL`. Fungsi `createListInduk()` dan `createListAnak()` mengosongkan list dengan mengatur `first` dan `last` menjadi `NULL`. Fungsi alokasi membuat node baru, mengisi data, dan mengatur seluruh pointer awalnya.

Pada operasi insertion, `insertFirstParent()` menempatkan node di awal list parent, `insertLastParent()` menempatkan node di akhir, sedangkan `insertAfterParent()` menyisipkan node setelah parent tertentu. Pola yang sama digunakan pada list child. Operasi deletion menangani kondisi list kosong, satu elemen, dan lebih dari satu elemen. Saat parent dihapus, `hapusListAnak()` dipanggil terlebih dahulu sehingga semua child pada parent tersebut ikut dihapus.

Fungsi `findParentByID()` menelusuri list parent sambil menyimpan posisi node. Fungsi `findChildByID()` menelusuri list parent dan list child secara bersarang, kemudian menampilkan informasi child sekaligus parent tempat child tersebut berada. Fungsi update mengubah nama kategori atau nama dan harga makanan. Sementara itu, `printStrukturMLL()` menampilkan seluruh hubungan parent-child secara hierarkis.

### 3. main.cpp

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

Program utama Guided menggunakan contoh data restoran. Pertama, program membuat list induk kosong kemudian membuat tiga kategori, yaitu Makanan Berat, Minuman, dan Dessert. Kategori tersebut dimasukkan menggunakan `insertFirstParent()`, `insertAfterParent()`, dan `insertLastParent()` untuk menguji beberapa posisi insertion.

Setelah itu, program membuat beberapa menu dan memasukkannya ke kategori masing-masing. Program mencetak tampilan awal menu, menguji pencarian kategori `K02`, pencarian menu `M01`, serta pencarian ID yang tidak ada yaitu `X99`. Pada bagian update, nama kategori Dessert diubah menjadi Makanan Penutup dan data Nasi Goreng Spesial diubah menjadi Nasgor Gila dengan harga baru. Terakhir, child Jus Alpukat dan parent terakhir dihapus. Rangkaian pengujian tersebut memperlihatkan operasi utama MLL mulai dari create, insert, find, update, print, sampai delete.

## Unguided

### 1. Implementasi Multi Linked List

Buatlah ADT Multi Linked List menggunakan doubly linked list untuk list induk dan list anak. Program harus menguji operasi pembuatan list, alokasi, pencarian elemen, penyisipan di awal/akhir/setelah node tertentu, penghapusan elemen, pencetakan isi list, penghitungan jumlah node, dan penghapusan seluruh list.

#### multilist.h

```C++
/* file : multilist.h */
/* ADT multi linked list (induk-anak), doubly linked list, representasi pointer */
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <cstddef>
using namespace std;

#define Nil NULL
#define boolean bool

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

/* list kosong jika L.first = Nil */
struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

/********* pengecekan apakah list kosong *********/
boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

/********* pembuatan list kosong *********/
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

/********* manajemen memori *********/
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

/********* penambahan elemen *********/
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

/********* penghapusan sebuah elemen *********/
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

/********* proses semua elemen list *********/
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

/********* proses terhadap list *********/
void delAll(listinduk &L);

#endif
```

#### multilist.cpp

```C++
/* file : multilist.cpp */
#include "multilist.h"

/********* pengecekan apakah list kosong *********/
boolean ListEmpty(listinduk L) {
    return L.first == Nil;
}

boolean ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

/********* pembuatan list kosong *********/
void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

/********* manajemen memori *********/
address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    if (Q != Nil) {
        Q->info = P;
        CreateListAnak(Q->lanak);
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first || !fFindElm(L, P)) {
        return Nil;
    }
    return P->prev;
}

/* Mengembalikan elemen sebelum elemen anak yang info-nya = X.
   Jika P tidak Nil dan P->info == X, maka P dipakai langsung;
   jika tidak, elemen dengan info X dicari dari awal list anak. */
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    address_anak Q;
    if (P != Nil && P->info == X && fFindElmanak(Lanak, P)) {
        Q = P;
    } else {
        Q = findElm(Lanak, X);
    }
    if (Q == Nil || Q == Lanak.first) {
        return Nil;
    }
    return Q->prev;
}

/********* penambahan elemen (induk) *********/
void insertFirst(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec == Nil) {
        insertFirst(L, P);
    } else if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

/********* penambahan elemen (anak) *********/
void insertFirstAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec == Nil) {
        insertFirstAnak(L, P);
    } else if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

/********* penghapusan sebuah elemen (induk) *********/
void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Prec->next;
    if (P == Nil) {
        return;
    }
    if (P == L.last) {
        delLast(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

/* Menghapus induk dengan info X beserta seluruh anaknya */
void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) {
        return;
    }
    address Q;
    if (P == L.first) {
        delFirst(L, Q);
    } else if (P == L.last) {
        delLast(L, Q);
    } else {
        delAfter(L, Q, P->prev);
    }
    /* hapus semua anak dari induk yang dihapus */
    address_anak A;
    while (!ListEmptyAnak(Q->lanak)) {
        delFirstAnak(Q->lanak, A);
        dealokasiAnak(A);
    }
    dealokasi(Q);
}

/********* penghapusan sebuah elemen (anak) *********/
void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Prec->next;
    if (P == Nil) {
        return;
    }
    if (P == L.last) {
        delLastAnak(L, P);
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) {
        return;
    }
    address_anak Q;
    if (P == L.first) {
        delFirstAnak(L, Q);
    } else if (P == L.last) {
        delLastAnak(L, Q);
    } else {
        delAfterAnak(L, Q, P->prev);
    }
    dealokasiAnak(Q);
}

/********* proses semua elemen list *********/
void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "(list induk kosong)" << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "Induk " << P->info << " -> ";
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L) {
    int n = 0;
    address P = L.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)" << endl;
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info << " ";
        P = P->next;
    }
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

/********* proses terhadap list *********/
void delAll(listinduk &L) {
    address P;
    address_anak A;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
    }
}
```

#### main.cpp

```C++
/* file : main.cpp */
#include "multilist.h"

int main() {
    listinduk L;
    address P, Q;
    address_anak A, B;

    CreateList(L);
    cout << "List kosong? " << (ListEmpty(L) ? "ya" : "tidak") << endl;

    /* ---- insert induk ---- */
    cout << "\n== Insert induk (first, last, after) ==" << endl;
    insertLast(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    P = findElm(L, 2);
    insertAfter(L, alokasi(3), P);      /* 1 2 3 4 */
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl;

    /* ---- insert anak ---- */
    cout << "\n== Insert anak ==" << endl;
    P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(13));
    insertFirstAnak(P->lanak, alokasiAnak(10));
    A = findElm(P->lanak, 11);
    insertAfterAnak(P->lanak, alokasiAnak(12), A);   /* 10 11 12 13 */

    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(31));
    insertLastAnak(P->lanak, alokasiAnak(32));

    P = findElm(L, 4);
    insertLastAnak(P->lanak, alokasiAnak(41));
    printInfo(L);
    P = findElm(L, 1);
    cout << "Jumlah anak induk 1: " << nbListAnak(P->lanak) << endl;

    /* ---- pencarian ---- */
    cout << "\n== Pencarian ==" << endl;
    Q = findElm(L, 3);
    cout << "findElm induk 3     : " << (Q != Nil ? "ditemukan" : "tidak ada") << endl;
    cout << "findElm induk 9     : " << (findElm(L, 9) != Nil ? "ditemukan" : "tidak ada") << endl;
    cout << "fFindElm(L, Q)      : " << (fFindElm(L, Q) ? "true" : "false") << endl;
    address R = findBefore(L, Q);
    cout << "findBefore induk 3  : " << (R != Nil ? R->info : -1) << endl;
    R = findBefore(L, L.first);
    cout << "findBefore induk 1  : " << (R != Nil ? "ada" : "Nil") << endl;
    P = findElm(L, 1);
    A = findElm(P->lanak, 12);
    cout << "fFindElmanak anak 12: " << (fFindElmanak(P->lanak, A) ? "true" : "false") << endl;
    B = findBeforeAnak(P->lanak, 12, Nil);
    cout << "findBeforeAnak 12   : " << (B != Nil ? B->info : -1) << endl;

    /* ---- delete anak ---- */
    cout << "\n== Delete anak (induk 1) ==" << endl;
    P = findElm(L, 1);
    delFirstAnak(P->lanak, A);   dealokasiAnak(A);   /* hapus 10 */
    delLastAnak(P->lanak, A);    dealokasiAnak(A);   /* hapus 13 */
    printInfoAnak(P->lanak);                         /* 11 12 */
    delPAnak(P->lanak, 12);
    printInfoAnak(P->lanak);                         /* 11 */

    Q = findElm(L, 3);
    A = Q->lanak.first;
    delAfterAnak(Q->lanak, B, A);                    /* hapus 32 */
    dealokasiAnak(B);
    cout << "Anak induk 3 setelah delAfterAnak: ";
    printInfoAnak(Q->lanak);

    /* ---- delete induk ---- */
    cout << "\n== Delete induk ==" << endl;
    delFirst(L, P);                                  /* hapus induk 1 (anak ikut dihapus) */
    while (!ListEmptyAnak(P->lanak)) {
        delFirstAnak(P->lanak, A);
        dealokasiAnak(A);
    }
    dealokasi(P);
    printInfo(L);

    delP(L, 3);                                      /* hapus induk 3 beserta anaknya */
    cout << "Setelah delP(3):" << endl;
    printInfo(L);

    P = findElm(L, 2);
    delAfter(L, Q, P);                               /* hapus induk setelah 2 (yaitu 4) */
    while (!ListEmptyAnak(Q->lanak)) {
        delFirstAnak(Q->lanak, A);
        dealokasiAnak(A);
    }
    dealokasi(Q);
    cout << "Setelah delAfter:" << endl;
    printInfo(L);

    /* ---- delAll ---- */
    cout << "\n== delAll ==" << endl;
    insertLast(L, alokasi(5));
    insertLastAnak(L.last->lanak, alokasiAnak(51));
    printInfo(L);
    delAll(L);
    printInfo(L);
    cout << "List kosong? " << (ListEmpty(L) ? "ya" : "tidak") << endl;

    return 0;
}
```

### Output Unguided 1 :

![Screenshot Output Unguided 1_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2011/UNGUIDED/SOAL1/output.png)

Program Unguided 1 menggunakan `listinduk` untuk menyimpan node parent dan `listanak` untuk menyimpan child di dalam parent tertentu. Pada awal program dibuat list kosong, kemudian node induk 2 dimasukkan dengan `insertLast()`, node 1 dengan `insertFirst()`, node 4 dengan `insertLast()`, dan node 3 setelah node 2. Hasilnya adalah urutan induk 1, 2, 3, 4.

Selanjutnya, child 10, 11, 12, dan 13 dimasukkan ke parent 1 dengan kombinasi insert first, insert last, dan insert after. Parent 3 diberi child 31 dan 32, sedangkan parent 4 diberi child 41. Program lalu menguji `findElm()` untuk mencari induk dan child, `fFindElm()` serta `fFindElmanak()` untuk memeriksa apakah alamat node benar-benar berada di dalam list, dan `findBefore()` serta `findBeforeAnak()` untuk memperoleh node sebelumnya.

Bagian penghapusan menguji delete first, delete last, delete after, dan delete berdasarkan nilai. Ketika parent dihapus, seluruh child di dalamnya dilepas dan didealokasi. Pada akhir program, `delAll()` menghapus semua parent dan child sekaligus. Dengan demikian, program memperlihatkan pengelolaan hubungan dua tingkat beserta manajemen memori pada Multi Linked List.

### 2. Implementasi Circular Singly Linked List

Buatlah ADT circular singly linked list untuk menyimpan data mahasiswa berupa nama, NIM, jenis kelamin, dan IPK. Implementasikan operasi create list, alokasi, dealokasi, insert first, insert after, insert last, delete first, delete after, delete last, pencarian berdasarkan NIM, dan pencetakan seluruh data.

#### circularlist.h

```C++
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
```

#### circularlist.cpp

```C++
/* file : circularlist.cpp */
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil) {
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (P == Nil) {
        return;
    }
    if (P->next == P) {
        L.First = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        L.First = P->next;
        last->next = L.First;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.First == Nil || Prec == Nil) {
        return;
    }
    P = Prec->next;
    if (P == Prec) {            /* hanya satu elemen: tidak ada "setelah" */
        P = Nil;
        return;
    }
    if (P == L.First) {         /* elemen setelah Prec adalah First */
        deleteFirst(L, P);
    } else {
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) {
        return;
    }
    if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
    } else {
        address Q = L.First;
        while (Q->next->next != L.First) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
    }
    P->next = Nil;
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}
```

#### main.cpp

```C++
/* file : main.cpp */
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    /**
     * PR : mengalokasikan sebuah elemen list dengan info sesuai input
     * FS : address P menunjuk elemen dengan info sesuai input
     */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    /* ---- uji tambahan: findElm tidak ketemu dan delete ---- */
    x.nim = "99";
    cout << "findElm nim 99: " << (findElm(L, x) == Nil ? "Nil" : "ada") << endl;

    cout << "\ncoba delete first, after (setelah nim 03), dan last" << endl;
    address D;
    deleteFirst(L, D);
    cout << "deleteFirst : " << D->info.nama << endl;
    dealokasi(D);

    x.nim = "03";
    P1 = findElm(L, x);
    deleteAfter(L, P1, D);
    cout << "deleteAfter : " << D->info.nama << endl;
    dealokasi(D);

    deleteLast(L, D);
    cout << "deleteLast  : " << D->info.nama << endl;
    dealokasi(D);

    cout << endl;
    printInfo(L);
    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2011/UNGUIDED/SOAL2/output1.0.png)

##### Output 2
![Screenshot Output Unguided 2_2](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2011/UNGUIDED/SOAL2/output1.1.png)

Program Unguided 2 membentuk circular list mahasiswa dengan `First` sebagai penunjuk elemen pertama. Data Danu dimasukkan menggunakan `insertFirst()`, kemudian Fahmi dengan `insertLast()`, Bobi dan Ali dengan `insertFirst()`, serta Gita dengan `insertLast()`. Data Cindi, Hilmi, dan Eli disisipkan setelah mahasiswa dengan NIM tertentu menggunakan `insertAfter()`.

Fungsi `printInfo()` menampilkan seluruh data mahasiswa. Karena list berbentuk circular, traversal menggunakan `do-while` dan berhenti saat pointer kembali ke `First`. Program juga menguji pencarian NIM 99 yang tidak ditemukan. Setelah itu, `deleteFirst()` menghapus elemen pertama, `deleteAfter()` menghapus mahasiswa setelah NIM 03, dan `deleteLast()` menghapus elemen terakhir. Setiap node yang dilepas kemudian diproses oleh `dealokasi()` agar memori dikembalikan ke sistem.

## Kesimpulan
Berdasarkan praktikum Modul 11, Multi Linked List dapat digunakan untuk merepresentasikan data bertingkat melalui hubungan antara node induk dan node anak. Implementasi dengan doubly linked list memungkinkan proses insert, delete, find, update, dan traversal dilakukan secara terstruktur. Penghapusan parent harus disertai penghapusan seluruh child agar tidak meninggalkan node yang tidak lagi terhubung dan mencegah kebocoran memori.

Circular Singly Linked List memiliki karakteristik khusus berupa pointer node terakhir yang kembali ke node pertama. Oleh sebab itu, setiap operasi harus memperhatikan kondisi list kosong, satu elemen, dan banyak elemen. Traversal juga harus menggunakan kondisi kembali ke `First`. Dari kedua latihan tersebut dapat dipahami bahwa ketepatan pengaturan pointer dan dealokasi merupakan bagian penting dalam implementasi struktur data linked list menggunakan C++.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.

