#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    adrNode A = G.first;
    adrNode B = A->Next;
    adrNode C = B->Next;
    adrNode D = C->Next;
    adrNode E = D->Next;
    adrNode F = E->Next;
    adrNode Gn = F->Next;   
    adrNode H = Gn->Next;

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
    return 0;
}