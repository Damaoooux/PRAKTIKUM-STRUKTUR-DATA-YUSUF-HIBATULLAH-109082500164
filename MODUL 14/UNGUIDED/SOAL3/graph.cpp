#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

// Menambah satu edge dari asal ke tujuan (di akhir list edge)
static void AddEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge;
    E->Node = tujuan;
    E->Next = NULL;

    if (asal->firstEdge == NULL) {
        asal->firstEdge = E;
    } else {
        adrEdge Q = asal->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

// Graph tidak berarah, jadi edge dibuat dua arah
void ConnectNode(adrNode &N1, adrNode &N2) {
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

// DFS rekursif: kunjungi node, lalu telusuri tetangga yang belum dikunjungi
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        PrintDFS(G, E->Node);
        E = E->Next;
    }
}

// BFS: kunjungi node per level memakai antrean (array)
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }

    // reset penanda, supaya bisa dipanggil setelah DFS
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        P->visited = 0;
    }

    adrNode antrean[100];   // maksimal 100 node
    int depan = 0;
    int belakang = 0;

    antrean[belakang++] = N;
    N->visited = 1;

    while (depan < belakang) {
        adrNode P = antrean[depan++];
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                antrean[belakang++] = E->Node;
            }
            E = E->Next;
        }
    }
}
