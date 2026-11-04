
#include "Doublylist.h"

int main() {
    List L;
    infotype x;
    address P, Prec;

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

    cout << endl;

    cout << "Masukkan Nomor Polisi yang akan dihapus : ";
    cin >> x.nopol;

    P = findElm(L, x);

    if (P != NULL) {
        if (P == L.First) {
            deleteFirst(L, P);
        } else if (P == L.Last) {
            deleteLast(L, P);
        } else {
            Prec = P->prev;
            deleteAfter(Prec, P);
        }

        dealokasi(P);

        cout << "Data dengan nomor polisi "
             << x.nopol
             << " berhasil dihapus." << endl;
    } else {
        cout << "Data kendaraan tidak ditemukan." << endl;
    }

    cout << endl;
    cout << "DATA LIST 1" << endl;
    printInfo(L);

    return 0;
}
