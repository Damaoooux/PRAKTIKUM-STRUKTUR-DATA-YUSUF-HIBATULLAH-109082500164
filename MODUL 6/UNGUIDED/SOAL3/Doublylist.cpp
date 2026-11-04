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


address findElm(List L, infotype x) {
    address P = L.First;

    while (P != NULL) {
        if (P->info.nopol == x.nopol) {
            return P;
        }
        P = P->next;
    }

    return NULL;
}


void deleteFirst(List &L, address &P) {
    P = L.First;

    if (P != NULL) {
        if (L.First == L.Last) {
            L.First = NULL;
            L.Last = NULL;
        } else {
            L.First = P->next;
            L.First->prev = NULL;
        }

        P->next = NULL;
        P->prev = NULL;
    }
}


void deleteLast(List &L, address &P) {
    P = L.Last;

    if (P != NULL) {
        if (L.First == L.Last) {
            L.First = NULL;
            L.Last = NULL;
        } else {
            L.Last = P->prev;
            L.Last->next = NULL;
        }

        P->next = NULL;
        P->prev = NULL;
    }
}


void deleteAfter(address Prec, address &P) {
    P = NULL;

    if (Prec != NULL && Prec->next != NULL) {
        P = Prec->next;

        Prec->next = P->next;

        if (P->next != NULL) {
            P->next->prev = Prec;
        }

        P->next = NULL;
        P->prev = NULL;
    }
}

