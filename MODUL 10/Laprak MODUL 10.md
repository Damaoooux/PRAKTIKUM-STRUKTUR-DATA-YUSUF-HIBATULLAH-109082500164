# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BINARY SEARCH TREE)</h1>
<p align="center">YUSUF HIBATULLAH - 109082500164</p>

## Dasar Teori
Tree (pohon) merupakan struktur data non-linier yang merepresentasikan hubungan hierarkis antar elemen data yang disebut *node* atau simpul [1]. Berbeda dengan struktur data linier seperti array atau linked list yang menyusun data secara berurutan, tree memiliki satu *node* paling atas yang disebut *root* (akar) dan bercabang ke *node-node* di bawahnya yang disebut *child* (anak) [1]. *Node* yang tidak memiliki *child* disebut *leaf* (daun), sedangkan *node* yang memiliki *child* disebut *parent* (induk), dan *node-node* yang memiliki *parent* yang sama disebut *sibling* [1].

Salah satu jenis tree yang paling sering digunakan adalah *Binary Tree* (pohon biner), yaitu tree di mana setiap *node* maksimal memiliki dua *child*, yakni *left child* (anak kiri) dan *right child* (anak kanan) [1]. Pengembangan lebih lanjut dari *Binary Tree* adalah *Binary Search Tree* (BST). Pada *Binary Search Tree*, setiap *node* memenuhi aturan keterurutan: nilai pada seluruh *node* di *subtree* kiri selalu lebih kecil daripada nilai *node* induknya, sedangkan nilai pada seluruh *node* di *subtree* kanan selalu lebih besar daripada nilai *node* induknya [1]. Sifat ini membuat operasi pencarian, penyisipan (*insert*), dan penghapusan (*delete*) data menjadi lebih terstruktur dan efisien [1], [2].

Dalam implementasi menggunakan bahasa C++, BST umumnya dibangun dengan konsep *Abstract Data Type* (ADT) menggunakan *linked list* dinamis (*pointer*) yang memisahkan deklarasi tipe data serta fungsi pada file header (`.h`), implementasi fungsi pada file `.cpp`, dan program utama pada `main.cpp` [2]. Selain operasi dasar seperti penyisipan dan pencarian, BST juga mendukung penelusuran (*traversal*) untuk mengunjungi seluruh *node* dalam tree dengan tiga metode utama [1]:

1. **Pre-Order**: Mengunjungi *root* terlebih dahulu, kemudian menelusuri *subtree* kiri, lalu *subtree* kanan (*Root - Left - Right*).
2. **In-Order**: Menelusuri *subtree* kiri terlebih dahulu, kemudian mengunjungi *root*, lalu *subtree* kanan (*Left - Root - Right*). Pada BST, penelusuran *In-Order* menghasilkan data yang terurut dari nilai terkecil ke terbesar.
3. **Post-Order**: Menelusuri *subtree* kiri terlebih dahulu, kemudian *subtree* kanan, lalu mengunjungi *root* (*Left - Right - Root*).

## Guided 

### bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### bst.cpp

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### main.cpp

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

Program ini menerapkan struktur data *Binary Search Tree* (BST) dengan memisahkan kode ke dalam tiga file, yaitu `bst.h`, `bst.cpp`, dan `main.cpp`. File `bst.h` mendefinisikan struktur `BST` yang menyimpan data `angka` serta pointer `left` dan `right`, beserta tipe pointer `node` dan `BinTree`, serta mendeklarasikan seluruh operasi tree. File `bst.cpp` mengimplementasikan operasi dasar seperti `createTree()`, `isEmpty()`, `alokasi()`, `dealokasi()`, `insertNode()` secara rekursif berdasarkan perbandingan nilai, `searchByData()` yang juga menampilkan informasi *parent*, *sibling*, serta *child* kiri dan kanan, dan tiga metode *traversal* (`preOrder()`, `inOrder()`, `postOrder()`). Selain itu terdapat fungsi `deleteNode()` untuk menangani penghapusan *leaf*, *node* dengan satu *child*, maupun *node* dengan dua *child* menggunakan *successor* dari `mostLeft(tree->right)`, serta fungsi `mostRight()`, `mostLeft()`, `deleteTree()`, `size()`, dan `height()`. Sementara itu, `main.cpp` menyediakan antarmuka menu interaktif berbasis perulangan `do-while` agar pengguna dapat menguji seluruh operasi BST tersebut.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h” Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”

#### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

#### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

#### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```

#### Output Unguided 1 :
![Screenshot Output Unguided 1_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2010/Unguided/soal%201/output1.png)

Program ini mengimplementasikan ADT *Binary Search Tree* (BST) menggunakan *linked list* yang dibagi menjadi tiga file, yaitu `bstree.h`, `bstree.cpp`, dan `main.cpp`. File `bstree.h` mendefinisikan tipe `infotype` sebagai `int`, pointer `address` ke `struct Node` yang memiliki komponen `info`, `left`, dan `right`, serta mendeklarasikan fungsi `alokasi()`, `insertNode()`, `findNode()`, dan `printInorder()`. Pada `bstree.cpp`, fungsi `alokasi()` membuat *node* baru dengan nilai `x` dan pointer anak bernilai `Nil`. Prosedur `insertNode()` menyisipkan nilai secara rekursif ke *subtree* kiri jika `x < root->info` atau ke *subtree* kanan jika `x > root->info` (nilai duplikat diabaikan karena tidak ada cabang `else` untuk `x == root->info`). Fungsi `findNode()` mencari *node* secara rekursif berdasarkan nilai `x`, sedangkan `printInorder()` menampilkan isi tree secara *In-Order* (*left - root - right*). Pada `main.cpp`, program menginisialisasi `root = Nil`, menyisipkan nilai `1, 2, 6, 4, 5, 3, 6, 7`, lalu mencetak hasil *traversal In-Order*.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut. (fungsi hitungJumlahNode, hitungTotalInfo, hitungKedalaman)

#### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Fungsi tambahan nomor 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

#endif
```

#### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0) + start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}
```

#### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    
    return 0;
}
```

#### Output Unguided 2 :
![Screenshot Output Unguided 2_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2010/Unguided/soal%202/output2.png)

Program ini merupakan pengembangan dari soal 1 dengan menambahkan tiga fungsi rekursif pada `bstree.h` dan `bstree.cpp`. Fungsi `hitungJumlahNode(address root)` mengembalikan `0` apabila `root == Nil`, dan menjumlahkan `1` ditambah jumlah *node* pada *subtree* kiri dan kanan. Fungsi `hitungTotalInfo(address root, int start)` menjumlahkan seluruh nilai `info` pada setiap *node* di tree bersama nilai awal `start` (bernilai default `0`). Sementara itu, fungsi `hitungKedalaman(address root, int start)` menelusuri kedalaman *subtree* kiri dan kanan secara rekursif dengan menambah `start + 1` pada setiap level, lalu mengembalikan nilai maksimum antara kedalaman kiri dan kanan. Pada `main.cpp`, setelah menyisipkan data yang sama dengan soal 1, program menampilkan hasil `printInorder(root)` diikuti nilai kedalaman, jumlah *node*, dan total `info`.

### 3. Print tree secara pre-order dan post-order.

#### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Fungsi nomor 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

// Prosedur tambahan nomor 3
void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    return root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0) + start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

// Implementasi Pre-Order (Root - Left - Right)
void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

// Implementasi Post-Order (Left - Right - Root)
void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

#### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    
    // Membentuk tree sesuai Gambar 10-18
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "In-Order   : ";
    printInorder(root);
    cout << endl;

    cout << "Pre-Order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-Order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

#### Output Unguided 3 :
![Screenshot Output Unguided 3_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2010/Unguided/soal%203/output3.png)

Program ini menambahkan dua prosedur *traversal* baru pada `bstree.h` dan `bstree.cpp`, yaitu `printPreorder()` dan `printPostorder()`. Prosedur `printPreorder()` mencetak `root->info` terlebih dahulu sebelum menelusuri *subtree* kiri dan kanan secara rekursif (*Root - Left - Right*). Sebaliknya, `printPostorder()` menelusuri *subtree* kiri dan kanan terlebih dahulu secara rekursif sebelum mencetak `root->info` (*Left - Right - Root*). Pada `main.cpp`, tree dibentuk dengan menyisipkan data secara berurutan yaitu `6, 4, 7, 2, 5, 1, 3`, kemudian ditampilkan menggunakan ketiga metode *traversal*: `printInorder(root)`, `printPreorder(root)`, dan `printPostorder(root)`.

## Kesimpulan
Berdasarkan hasil praktikum yang telah dilakukan pada Modul 10, dapat disimpulkan bahwa *Binary Search Tree* (BST) adalah struktur data tree biner yang menjaga keterurutan data pada setiap *node*, di mana nilai pada *subtree* kiri lebih kecil daripada *root* dan nilai pada *subtree* kanan lebih besar daripada *root*. Penerapan BST menggunakan konsep *Abstract Data Type* (ADT) berbasis *linked list* membuat pengelolaan memori lebih dinamis dan kode lebih terstruktur karena dipisahkan ke dalam file header (`.h`), implementasi (`.cpp`), dan program utama (`main.cpp`).

Selain operasi dasar seperti alokasi, penyisipan (*insert*), pencarian (*find*), dan penghapusan (*delete*), struktur rekursif pada BST memudahkan perhitungan metrik tree seperti jumlah *node*, total nilai `info`, dan kedalaman (*depth*) tree, serta penelusuran seluruh elemen menggunakan metode *Pre-Order*, *In-Order*, dan *Post-Order*.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
