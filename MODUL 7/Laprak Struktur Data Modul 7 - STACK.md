# <h1 align="center">Laporan Praktikum Modul 7 - STACK</h1>
<p align="center">Yusuf Hibatullah - 109082500164</p>

## Dasar Teori

### A. Pengertian Stack<br/>
Stack merupakan salah satu bentuk struktur data dimana prinsip operasi yang digunakan seperti
tumpukan. Seperti halnya tumpukan, elemen yang bisa diambil terlebih dahulu adalah elemen yang
paling atas, atau elemen yang pertama kali masuk, prinsip ini biasa disebut LIFO (Last In First Out).

### B. Komponen-Komponen dalam Stack<br/>
Komponen – komponen dalam stack pada dasarnya sama dengan komponen pada Singly linked list.
Hanya saja akses pada stack hanya bisa dilakukan pada awal stack saja.

atas bentuk stack mirip seperti list linear, yang terdiri dari elemen – elemen yang saling terkait.
Komponen utama dalam stack yang berfungsi untuk mengakses data dalam stack adalah elemen
paling awal saja yang disebut “Top”. Pendeklarasian tipedata stack:

#### 1. Dalam stack hanya terdapat TOP.
#### 2. Tipe address adalah tipe elemen stack yang sama dengan elemen dalam list lainnya.

### C. Operasi-Operasi dalam Stack<br/>
Dalam stack ada dua operasi utama, yaitu operasi penyisipan (Push) dan operasi pengambilan (Pop).


#### 1. Push.
Adalah operasi menyisipkan elemen pada tumpukan data. Fungsi ini sama dengan fungsi insert first
pada list biasa.

#### 2. POP
Adalah operasi pengambilan data dalam list. Operasi ini mirip dengan operasi delete first dalam list
linear, karena elemen yang paling pertama kali diakses adalah elemen paling atas atau elemen paling
awal saja.

### D. Primitif-Primitif dalam Stack<br/>
Primitif-primitif dalam stack pada dasarnya sama dengan primitif-primitif pada list lainnya. Malahan
primitif dalam stack lebih sedikit, karena dalam stack hanya melakukan operasi-operasi terhadap
elemen paling atas.

Primitif -primitif dalam stack :
#### 1. createStack().
#### 2. isEmpty().
#### 3. alokasi().
#### 4. dealokasi()
#### 5. Fungsi – fungsi pencarian
#### 6. Dan fungsi – fungsi primitif lainnya.

## Guided 

### 1. stack.h

```C++
/* file : stack.h
   contoh ADT stack dengan representasi tabel */
#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED
#include <iostream>
using namespace std;

struct infotype {
    char nim[20];
    char nama[20];
};
struct Stack {
    infotype info[10];
    int Top;
};

/* prototype */
/******** pengecekan apakah Stack kosong *********/
int isEmpty(Stack S);
/* mengembalikan nilai 0 jika stack kosong */
/******** pembuatan Stack ********/
void createStack(Stack &S);
/* I.S. sembarang
   F.S. terbentuk stack dengan Top=0 */
/******** penambahan elemen pada Stack ********/
void push(Stack &S, infotype X);
/* I.S. Stack mungkin kosong
   F.S. menambahkan elemen pada stack dengan nilai X, TOP=TOP+1 */
/******** penghapusan elemen pada list ********/
void pop(Stack &S, infotype &X);
/* I.S. stack tidak kosong
   F.S. nilai info pada indeks TOP disimpan pada X, kemudian TOP=TOP-1 */
/******** proses semua elemen list *********/
void viewStack(Stack S);
/* I.S. stack mungkin kosong
   F.S. jika stack tidak kosong menampilkan semua info yang ada pada stack
*/
#endif // STACK_H_INCLUDED
```

### 2. stack.cpp

```C++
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
```

### 3. main.cpp

```C++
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
```
Setiap elemen di dalam stack menyimpan data mahasiswa berupa nim dan nama dengan prinsip kerja LIFO (Last In, First Out), di mana elemen yang terakhir masuk akan menjadi yang pertama keluar. Pada alur eksekusinya di main.cpp, program dimulai dengan menginisialisasi stack kosong (Top = 0) menggunakan fungsi createStack, lalu memasukkan tiga data mahasiswa secara berurutan ke dalam stack melalui operasi push dan menampilkan seluruh isinya dari posisi paling atas (Top) menggunakan viewStack. Selanjutnya, program mendemonstrasikan penghapusan satu elemen teratas menggunakan operasi pop untuk menampilkan data yang dikeluarkan, diikuti dengan perulangan while yang terus melakukan pop hingga fungsi isEmpty mendeteksi bahwa stack telah kembali kosong sepenuhnya.

## Unguided 

### 1. Buatlah ADT Stack menggunakan ARRAY sebagai berikut di dalam file “stack.h”, Buatlah implementasi ADT Stack menggunakan Array pada file “stack.cpp” dan “main.cpp”

#### stack.h
```C++
#ifndef STACK_H
#define STACK_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void Push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void createStack(Stack &S) {
    S.top = -1;                
}

void Push(Stack &S, infotype x) {
    if (S.top < 19) {
        S.top++;
        S.info[S.top] = x;
    } else {
        cout << "Stack penuh!" << endl;
    }
}

infotype pop(Stack &S) {
    if (S.top >= 0) {
        infotype x = S.info[S.top];
        S.top--;
        return x;
    }
    cout << "Stack kosong!" << endl;
    return -1;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int i = 0, j = S.top;
    while (i < j) {
        infotype temp = S.info[i];
        S.info[i] = S.info[j];
        S.info[j] = temp;
        i++;
        j--;
    }
}
```

#### main.cpp
```C++
#include "stack.h"

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    Push(S, 3);
    Push(S, 4);
    Push(S, 8);
    pop(S);
    Push(S, 2);
    Push(S, 3);
    pop(S);
    Push(S, 9);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%207/UNGUIDED/SOAL1/output1.png)

stack.h sebagai deklarasi struktur Stack dan prototipe fungsi, stack.cpp sebagai definisi operasi dasar (seperti createStack untuk inisialisasi, Push untuk menambah data, pop untuk menghapus data teratas, printInfo untuk mencetak isi tumpukan dari posisi teratas, serta balikStack untuk membalik urutan elemen), dan main.cpp sebagai program utama yang menguji rangkaian operasi tersebut. Saat dijalankan, main.cpp melakukan serangkaian penambahan dan penghapusan angka yang menyisakan tumpukan 9 2 4 3, kemudian membalik urutan elemennya menggunakan fungsi balikStack sehingga hasil akhirnya menjadi 3 4 2 9. 

### 2. Tambahkan prosedur pushAscending( in/out S : Stack, in x : integer)

#### stack.h
```C++
#ifndef STACK_H
#define STACK_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void Push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);
void pushAscending(Stack &S, infotype x);

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void createStack(Stack &S) {
    S.top = -1;                
}

void Push(Stack &S, infotype x) {
    if (S.top < 19) {
        S.top++;
        S.info[S.top] = x;
    } else {
        cout << "Stack penuh!" << endl;
    }
}

infotype pop(Stack &S) {
    if (S.top >= 0) {
        infotype x = S.info[S.top];
        S.top--;
        return x;
    }
    cout << "Stack kosong!" << endl;
    return -1;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int i = 0, j = S.top;
    while (i < j) {
        infotype temp = S.info[i];
        S.info[i] = S.info[j];
        S.info[j] = temp;
        i++;
        j--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top >= 19) {
        cout << "Stack penuh!" << endl;
        return;
    }
    int i = S.top;
    while (i >= 0 && S.info[i] > x) {
        S.info[i + 1] = S.info[i];
        i--;
    }
    S.info[i + 1] = x;
    S.top++;
}
```

#### main.cpp
```C++
#include "stack.h"

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    pushAscending(S, 3);
    pushAscending(S, 4);
    pushAscending(S, 8);
    pushAscending(S, 2);
    pushAscending(S, 3);
    pushAscending(S, 9);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%207/UNGUIDED/SOAL2/output1.png)

Pada alur eksekusinya di main.cpp, program dimulai dengan membuat sebuah stack kosong dan memasukkan enam angka (3, 4, 8, 2, 3, dan 9) menggunakan fungsi pushAscending. Fungsi ini bekerja dengan menggeser elemen-elemen yang lebih besar ke atas sehingga data tersimpan secara terurut dari bawah ke atas, menghasilkan tampilan 9 8 4 3 3 2 saat dicetak pertama kali. Selanjutnya, program memanggil fungsi balikStack yang menukar posisi elemen dari indeks teratas dan terbawah secara berpasangan hingga ke tengah. Hasil akhirnya, urutan data di dalam stack pun berbalik menjadi 2 3 3 4 8 9 

### 3. Tambahkan prosedur getInputStream( in/out S : Stack ). Prosedur akan terus membaca dan menerima input user dan memasukkan setiap input ke dalam stack hingga user menekan tombol enter. Contoh: gunakan cin.get() untuk mendapatkan inputan user.

#### stack.h
```C++
#ifndef STACK_H
#define STACK_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void createStack(Stack &S);
void Push(Stack &S, infotype x);
infotype pop(Stack &S);
void printInfo(Stack S);
void balikStack(Stack &S);
void pushAscending(Stack &S, infotype x);
void getInputStream(Stack &S);

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void createStack(Stack &S) {
    S.top = -1;                
}

void Push(Stack &S, infotype x) {
    if (S.top < 19) {
        S.top++;
        S.info[S.top] = x;
    } else {
        cout << "Stack penuh!" << endl;
    }
}

infotype pop(Stack &S) {
    if (S.top >= 0) {
        infotype x = S.info[S.top];
        S.top--;
        return x;
    }
    cout << "Stack kosong!" << endl;
    return -1;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    for (int i = S.top; i >= 0; i--) {
        cout << S.info[i] << " ";
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int i = 0, j = S.top;
    while (i < j) {
        infotype temp = S.info[i];
        S.info[i] = S.info[j];
        S.info[j] = temp;
        i++;
        j--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top >= 19) {
        cout << "Stack penuh!" << endl;
        return;
    }
    int i = S.top;
    while (i >= 0 && S.info[i] > x) {
        S.info[i + 1] = S.info[i];
        i--;
    }
    S.info[i + 1] = x;
    S.top++;
}

void getInputStream(Stack &S) {
    char c = cin.get();
    while (c != '\n') {
        if (c >= '0' && c <= '9') {
            Push(S, c - '0');  
        }
        c = cin.get();
    }
}
```

#### main.cpp
```C++
#include "stack.h"

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    getInputStream(S);
    printInfo(S);
    cout << "balik stack" << endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%207/UNGUIDED/SOAL3/output1.png)

Saat dijalankan, program akan menginisialisasi stack kosong (top = -1), lalu membaca deretan karakter angka dari input pengguna hingga tombol Enter ditekan untuk dimasukkan ke dalam stack melalui fungsi getInputStream. Setelah menampilkan isi tumpukan dari elemen paling atas (TOP) ke bawah menggunakan fungsi printInfo, program akan membalikkan urutan seluruh elemen di dalam stack tersebut menggunakan fungsi balikStack dan mencetak kembali hasilnya ke layar. Selain fungsi utama tersebut, berkas stack.cpp juga menyediakan fungsi pendukung lainnya seperti pop untuk mengambil elemen teratas dan pushAscending untuk memasukkan elemen secara terurut menaik.

## Kesimpulan
Berdasarkan praktikum ADT Stack menggunakan array dalam bahasa C++, dapat disimpulkan bahwa stack adalah struktur data yang bekerja dengan prinsip LIFO (Last In First Out), yaitu elemen yang terakhir dimasukkan akan menjadi elemen pertama yang dikeluarkan. Pada implementasi dengan array, prinsip ini diatur melalui variabel top yang menunjuk ke elemen teratas, dengan nilai -1 menandakan stack kosong. ADT Stack juga dipisahkan menjadi file header (stack.h) yang berisi definisi tipe dan deklarasi prosedur atau fungsi, serta file implementasi (stack.cpp) yang berisi isi dari setiap prosedur atau fungsi, sehingga program menjadi lebih terstruktur, mudah dibaca, dan dapat digunakan kembali oleh main.cpp.

Operasi dasar stack, yaitu createStack, Push, pop, dan printInfo, berhasil diimplementasikan. Push menaikkan top lalu mengisi elemen baru, sedangkan pop mengambil elemen teratas lalu menurunkan top. Selain itu, prosedur balikStack mampu membalik urutan isi stack dengan menukar elemen dari kedua ujung array hingga bertemu di tengah tanpa memerlukan stack tambahan. Prosedur pushAscending menjaga isi stack tetap terurut saat penambahan elemen dengan menggeser elemen yang lebih besar dari nilai baru ke atas, lalu menyisipkan nilai tersebut pada posisi yang tepat, sehingga elemen terbesar selalu berada di top. Sementara itu, prosedur getInputStream memanfaatkan cin.get() untuk membaca input karakter per karakter hingga user menekan enter, kemudian mengubah karakter angka menjadi integer dan memasukkannya ke stack, sehingga angka yang diketik terakhir berada di top.

