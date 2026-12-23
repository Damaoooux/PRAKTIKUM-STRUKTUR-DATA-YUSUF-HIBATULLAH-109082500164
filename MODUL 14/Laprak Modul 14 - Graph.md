# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">YUSUF HIBATULLAH - 109082500164</p>

## Dasar Teori
Graph merupakan struktur data non-linier yang digunakan untuk merepresentasikan hubungan antarobjek. Objek pada graph disebut *vertex* atau *node*, sedangkan hubungan antarobjek disebut *edge* [1]. Graph dapat digunakan untuk merepresentasikan jaringan komputer, hubungan pertemanan, rute perjalanan, dan jaringan transportasi.

Graph terdiri atas sekumpulan *node* dan *edge*. Pada graph tidak berarah (*undirected graph*), hubungan antara dua *node* berlaku dua arah. Salah satu cara menyimpan graph adalah menggunakan *adjacency list*. Pada representasi ini, setiap *node* memiliki daftar *edge* yang berisi node-node tujuan yang terhubung dengannya [1].

Implementasi graph menggunakan bahasa C++ dapat memanfaatkan struktur data dinamis berbasis pointer. Setiap node menyimpan informasi node, status kunjungan, pointer ke edge pertama, dan pointer ke node berikutnya. Setiap edge menyimpan alamat node tujuan dan pointer ke edge berikutnya. Pemisahan kode ke dalam file header (`.h`), implementasi (`.cpp`), dan program utama (`main.cpp`) membuat implementasi ADT Graph lebih terstruktur [2].

Graph dapat ditelusuri menggunakan algoritma *Depth First Search* (DFS) dan *Breadth First Search* (BFS). DFS menelusuri graph secara mendalam dengan mengunjungi sebuah node kemudian melanjutkan ke tetangganya secara rekursif atau menggunakan stack. BFS menelusuri graph berdasarkan tingkat kedekatan node dengan memanfaatkan queue [1]. Status `visited` digunakan agar node tidak dikunjungi berulang kali.

## Guided 

### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge{
    adrNode Node;
    adrEdge Next;
};

struct Graph{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph startinfo);
void PrintDFS(Graph G, infoGraph startinfo);
#endif
```

### graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

void CreateGraph(Graph &G) { G.First = NULL; }

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL) G.First = nodeBaru;
    else {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL) nodeBantu = nodeBantu->Next;
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL) {
        if (nodeBantu->info == data) return nodeBantu;
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);
    if (node1 != NULL && node2 != NULL) {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge;
        node1->firstEdge = Edge1;
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    } else cout << "Node tidak ditemukan!" << endl;
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL) {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;
        while (edgeBantu != NULL && edgeBantu->Node != node2) {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }
        if (edgeBantu != NULL) {
            if (PrevE == NULL) node1->firstEdge = edgeBantu->Next;
            else PrevE->Next = edgeBantu->Next;
            delete edgeBantu;
        }
    }
}

void DeleteNode(Graph &G, infoGraph X)
{
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL) {
        cout << "Node tidak ditemukan." << endl;
        return;
    }
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL) {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL) {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    if (G.First == nodeHapus) G.First = nodeHapus->Next;
    else {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus) nodeBantu = nodeBantu->Next;
        nodeBantu->Next = nodeHapus->Next;
    }
    delete nodeHapus;
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL) {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL) {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL) {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);
    if (StartNode == NULL) return;
    queue<adrNode> Qyu;
    Qyu.push(StartNode);
    StartNode->visited = 1;
    cout << "BFS Traversal: ";
    while (!Qyu.empty()) {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL) {
            if (edgeBantu->Node->visited == 0) {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);
    if (StartNode == NULL) return;
    stack<adrNode> Stak;
    Stak.push(StartNode);
    cout << "DFS Traversal: ";
    while (!Stak.empty()) {
        adrNode nodeBantu = Stak.top();
        Stak.pop();
        if (nodeBantu->visited == 0) {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL) {
                if (edgeBantu->Node->visited == 0) Stak.push(edgeBantu->Node);
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

### main.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);
    InsertNode(G, 'A'); InsertNode(G, 'B'); InsertNode(G, 'C');
    InsertNode(G, 'D'); InsertNode(G, 'E'); InsertNode(G, 'F');

    ConnectNode(G, 'A', 'B'); ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C'); ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E'); ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F'); ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;
    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL) cout << "Node E berhasil terhapus" << endl;
    else cout << "Node E tidak berhasil terhapus" << endl;
    cout << endl;
    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

Program Guided membuat graph tidak berarah dengan enam node, yaitu A sampai F. `InsertNode()` menambahkan node ke linked list graph, sedangkan `ConnectNode()` membuat edge dua arah pada adjacency list. Program menampilkan adjacency list, traversal BFS menggunakan queue, traversal DFS menggunakan stack, lalu menghapus node E beserta edge yang berhubungan dengannya.

## Unguided 

### 1. Buatlah graph sesuai gambar dengan menggunakan adjacency list.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;
typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;
struct ElmNode { infoGraph info; int visited; adrEdge firstEdge; adrNode Next; };
struct ElmEdge { adrNode Node; adrEdge Next; };
struct Graph { adrNode first; };
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2);
void PrintInfoGraph(Graph G);
#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) { G.first = NULL; }

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X; P->visited = 0; P->firstEdge = NULL; P->Next = NULL;
    if (G.first == NULL) G.first = P;
    else { adrNode Q = G.first; while (Q->Next != NULL) Q = Q->Next; Q->Next = P; }
}

static void AddEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge; E->Node = tujuan; E->Next = NULL;
    if (asal->firstEdge == NULL) asal->firstEdge = E;
    else { adrEdge Q = asal->firstEdge; while (Q->Next != NULL) Q = Q->Next; Q->Next = E; }
}

void ConnectNode(adrNode &N1, adrNode &N2) { AddEdge(N1, N2); AddEdge(N2, N1); }

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) { cout << E->Node->info << " "; E = E->Next; }
        cout << endl; P = P->Next;
    }
}
```

#### main.cpp

```C++
#include "graph.h"

int main() {
    Graph G; CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);
    adrNode A = G.first; adrNode B = A->Next; adrNode C = B->Next;
    adrNode D = C->Next; adrNode E = D->Next; adrNode F = E->Next;
    adrNode Gn = F->Next; adrNode H = Gn->Next;
    ConnectNode(A, B); ConnectNode(A, C); ConnectNode(B, D); ConnectNode(B, E);
    ConnectNode(C, F); ConnectNode(C, Gn); ConnectNode(D, H); ConnectNode(E, H);
    ConnectNode(F, H); ConnectNode(Gn, H);
    PrintInfoGraph(G);
    return 0;
}
```

#### Output Unguided 1 :
![Screenshot Output Unguided 1_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2014/UNGUIDED/SOAL1/output1.png)

Program ini membuat graph tidak berarah dengan node A sampai H. `ConnectNode()` membuat edge dari kedua arah, sedangkan `PrintInfoGraph()` menampilkan adjacency list setiap node. Hasilnya menunjukkan hubungan antar-node sesuai graph yang dibentuk.

### 2. Buatlah fungsi untuk melakukan traversal DFS pada graph.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;
typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;
struct ElmNode { infoGraph info; int visited; adrEdge firstEdge; adrNode Next; };
struct ElmEdge { adrNode Node; adrEdge Next; };
struct Graph { adrNode first; };
void CreateGraph(Graph &G); void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2); void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) { G.first = NULL; }
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode; P->info = X; P->visited = 0;
    P->firstEdge = NULL; P->Next = NULL;
    if (G.first == NULL) G.first = P;
    else { adrNode Q = G.first; while (Q->Next != NULL) Q = Q->Next; Q->Next = P; }
}
static void AddEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge; E->Node = tujuan; E->Next = NULL;
    if (asal->firstEdge == NULL) asal->firstEdge = E;
    else { adrEdge Q = asal->firstEdge; while (Q->Next != NULL) Q = Q->Next; Q->Next = E; }
}
void ConnectNode(adrNode &N1, adrNode &N2) { AddEdge(N1, N2); AddEdge(N2, N1); }
void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) { cout << P->info << " : "; adrEdge E = P->firstEdge;
        while (E != NULL) { cout << E->Node->info << " "; E = E->Next; }
        cout << endl; P = P->Next; }
}
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1; cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != NULL) { PrintDFS(G, E->Node); E = E->Next; }
}
```

#### main.cpp

```C++
#include "graph.h"
int main() {
    Graph G; CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);
    adrNode A = G.first; adrNode B = A->Next; adrNode C = B->Next;
    adrNode D = C->Next; adrNode E = D->Next; adrNode F = E->Next;
    adrNode Gn = F->Next; adrNode H = Gn->Next;
    ConnectNode(A, B); ConnectNode(A, C); ConnectNode(B, D); ConnectNode(B, E);
    ConnectNode(C, F); ConnectNode(C, Gn); ConnectNode(D, H); ConnectNode(E, H);
    ConnectNode(F, H); ConnectNode(Gn, H);
    PrintInfoGraph(G); cout << "DFS dari A: "; PrintDFS(G, A); cout << endl;
    return 0;
}
```

#### Output Unguided 2 :
![Screenshot Output Unguided 2_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2014/UNGUIDED/SOAL2/output2.png)

Fungsi `PrintDFS()` menandai node yang dikunjungi melalui atribut `visited`, mencetak informasinya, lalu menelusuri setiap edge secara rekursif. Pengecekan `visited` mencegah traversal mengunjungi node yang sama berulang kali. DFS dari node A menghasilkan urutan A, B, D, H, E, F, C, dan G.

### 3. Buatlah fungsi untuk melakukan traversal DFS dan BFS pada graph.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;
typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;
struct ElmNode { infoGraph info; int visited; adrEdge firstEdge; adrNode Next; };
struct ElmEdge { adrNode Node; adrEdge Next; };
struct Graph { adrNode first; };
void CreateGraph(Graph &G); void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode &N1, adrNode &N2); void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N); void PrintBFS(Graph G, adrNode N);
#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) { G.first = NULL; }
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode; P->info = X; P->visited = 0;
    P->firstEdge = NULL; P->Next = NULL;
    if (G.first == NULL) G.first = P;
    else { adrNode Q = G.first; while (Q->Next != NULL) Q = Q->Next; Q->Next = P; }
}
static void AddEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge; E->Node = tujuan; E->Next = NULL;
    if (asal->firstEdge == NULL) asal->firstEdge = E;
    else { adrEdge Q = asal->firstEdge; while (Q->Next != NULL) Q = Q->Next; Q->Next = E; }
}
void ConnectNode(adrNode &N1, adrNode &N2) { AddEdge(N1, N2); AddEdge(N2, N1); }
void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) { cout << P->info << " : "; adrEdge E = P->firstEdge;
        while (E != NULL) { cout << E->Node->info << " "; E = E->Next; }
        cout << endl; P = P->Next; }
}
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1; cout << N->info << " "; adrEdge E = N->firstEdge;
    while (E != NULL) { PrintDFS(G, E->Node); E = E->Next; }
}
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    for (adrNode P = G.first; P != NULL; P = P->Next) P->visited = 0;
    adrNode antrean[100]; int depan = 0; int belakang = 0;
    antrean[belakang++] = N; N->visited = 1;
    while (depan < belakang) {
        adrNode P = antrean[depan++]; cout << P->info << " ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) { E->Node->visited = 1; antrean[belakang++] = E->Node; }
            E = E->Next;
        }
    }
}
```

#### main.cpp

```C++
#include "graph.h"
int main() {
    Graph G; CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) InsertNode(G, c);
    adrNode A = G.first; adrNode B = A->Next; adrNode C = B->Next;
    adrNode D = C->Next; adrNode E = D->Next; adrNode F = E->Next;
    adrNode Gn = F->Next; adrNode H = Gn->Next;
    ConnectNode(A, B); ConnectNode(A, C); ConnectNode(B, D); ConnectNode(B, E);
    ConnectNode(C, F); ConnectNode(C, Gn); ConnectNode(D, H); ConnectNode(E, H);
    ConnectNode(F, H); ConnectNode(Gn, H);
    PrintInfoGraph(G);
    cout << "DFS dari A: "; PrintDFS(G, A); cout << endl;
    cout << "BFS dari A: "; PrintBFS(G, A); cout << endl;
    return 0;
}
```

#### Output Unguided 3 :
![Screenshot Output Unguided 3_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%2014/UNGUIDED/SOAL3/output3.png)

Program ini menambahkan traversal BFS selain DFS. `PrintDFS()` melakukan penelusuran secara mendalam dengan rekursi, sedangkan `PrintBFS()` menggunakan array `antrean` sebagai queue untuk mengunjungi node berdasarkan tingkatnya. Status `visited` di-reset sebelum BFS agar BFS tetap dapat dijalankan setelah DFS. Hasil traversal dari A adalah DFS `A B D H E F C G` dan BFS `A B C D E F G H`.

## Kesimpulan
Berdasarkan hasil praktikum Modul 14, dapat disimpulkan bahwa graph merupakan struktur data yang efektif untuk merepresentasikan hubungan antarobjek menggunakan node dan edge. Representasi adjacency list menyimpan daftar node yang terhubung pada setiap node sehingga hubungan graph dapat ditampilkan dengan terstruktur.

Implementasi graph menggunakan linked list dan pointer dapat digunakan untuk membuat node, menambahkan edge dua arah, mencari node, memutus hubungan, dan menghapus node beserta edge yang terkait. Traversal DFS menelusuri graph secara mendalam menggunakan rekursi atau stack, sedangkan BFS menelusuri graph berdasarkan level menggunakan queue. Atribut `visited` diperlukan untuk mencegah node dikunjungi berulang kali, terutama pada graph tidak berarah.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
