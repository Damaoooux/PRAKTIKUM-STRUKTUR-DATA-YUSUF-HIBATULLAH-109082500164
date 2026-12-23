#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    // Masukkan node A sampai H
    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    // Ambil alamat tiap node (urut sesuai saat dimasukkan)
    adrNode A = G.first;
    adrNode B = A->Next;
    adrNode C = B->Next;
    adrNode D = C->Next;
    adrNode E = D->Next;
    adrNode F = E->Next;
    adrNode Gn = F->Next;   // Gn karena G sudah dipakai untuk Graph
    adrNode H = Gn->Next;

    // Hubungkan node sesuai gambar 14-14
    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gn);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gn, H);

    PrintInfoGraph(G);

    cout << "DFS dari A: ";
    PrintDFS(G, A);
    cout << endl;

    cout << "BFS dari A: ";
    PrintBFS(G, A);
    cout << endl;
    return 0;
}
