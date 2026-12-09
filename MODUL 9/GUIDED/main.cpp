#include <iostream>
#include "rekursif.h"

using namespace std;
int main(){
    int x

    cout << "menghitung pangkat 2 secara rekursif" << endl;
    cout << "masukkan nilai x : ";
    cin >> x;

    if (x < 0) {
        cout << "nilai x tidak boleh negatif" << endl;
    } else {
        cout << "hasil pangkat 2 dari " << x << " adalah : " << pangkat_2(x) << endl;
    }
    return 0;
}