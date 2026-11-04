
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

    cout << endl;

    cout << "masukkan nomor polisi yang dicari : ";
    cin >> x.nopol;

    P = findElm(L, x);

    if (P != NULL) {
        cout << "Nomor polisi : " << P->info.nopol << endl;
        cout << "Warna        : " << P->info.warna << endl;
        cout << "Tahun        : " << P->info.thnbuat << endl;
    } else {
        cout << "Data kendaraan tidak ditemukan" << endl;
    }

    return 0;
}
