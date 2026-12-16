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