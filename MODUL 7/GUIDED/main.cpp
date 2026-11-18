#include <iostream>
#include "stack.h"
#include <cstring>

using namespace std;

int main(){
    Stack S;
    infotype data, hasil;

    createStack(S);
    cout << "Stack baru dibuat, Top = " << S.Top << endl;
    viewStack(S);

    cout << endl << "--- Push 3 Data ---" << endl;
    strcpy(data.nim, "109082500164");
    strcpy(data.nama, "Yusuf Hibatullah");
    push(S, data);

    strcpy(data.nim, "109082500165");
    strcpy(data.nama, "Ahmad");
    push(S, data);

    strcpy(data.nim, "109082500166");
    strcpy(data.nama, "Budi");
    push(S, data);
    viewStack(S);

    cout << endl << "--- Pop 1 Data ---" << endl;
    pop(S, hasil);
    cout << "Data yang di-pop : " << hasil.nim << " - " << hasil.nama << endl << endl;
    viewStack(S);

    cout << endl << "--- Pop sampai Stack kosong ---" << endl;
    while (isEmpty(S) != 0) { 
    pop(S, hasil);
    cout << "Data yang di-pop : " << hasil.nim << " - " << hasil.nama << endl;
}
    viewStack(S);


    return 0;
}