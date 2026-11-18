#include "stack.h"
#include <cstring>

int isEmpty(Stack S){
    if (S.Top==0){
        return 0;
    } else {
        return 1;
    }
}

void createStack(Stack &S){
    S.Top=0;
}

void push(Stack &S, infotype X){
    if (S.Top < 10){
        S.Top = S.Top + 1;
        S.info[S.Top - 1] = X;
    } else {
        cout << "Stack penuh" << endl;
    }
}

void pop(Stack &S, infotype &X){
    if (isEmpty(S) != 0){
        X = S.info[S.Top - 1];
        S.Top = S.Top - 1;
    } else {
        strcpy(X.nim, "");
        strcpy(X.nama, "");
        cout << "Stack kosong" << endl;
    }
}

void viewStack(Stack S){
    if (isEmpty(S) == 0){
        cout << "Stack kosong" << endl;
    } else {
       cout << "Isi stack (dari TOP) : " << endl;
       for (int i = S.Top; i>=1; i--){
        cout << i << ". " << S.info[i-1].nim << " - " << S.info[i-1].nama << endl;
       }
    }
}


