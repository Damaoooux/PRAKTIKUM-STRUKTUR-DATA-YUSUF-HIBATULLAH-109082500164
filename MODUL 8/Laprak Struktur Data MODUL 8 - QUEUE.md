# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE</h1>
<p align="center">YUSUF HIBATULLAH - 109082500164</p>

## Dasar Teori
Queue (antrian) adalah struktur data linear yang menerapkan prinsip FIFO (First In First Out): elemen yang pertama masuk adalah elemen yang pertama keluar. Konsepnya sama dengan antrian di kehidupan sehari-hari, seperti antrian kasir atau antrian printer. Orang yang datang lebih dulu dilayani lebih dulu, dan orang baru bergabung di belakang antrian.

### A. Representasi Queue dengan Array<br/>
Queue dapat direpresentasikan menggunakan array berukuran tetap dan dua variabel indeks, yaitu head dan tail. Dalam bahasa C++, indeks array dimulai dari 0, dan kondisi queue kosong ditandai dengan head bernilai -1 dan tail bernilai -1. Terdapat tiga mekanisme pengelolaan head dan tail yang dapat diterapkan.

Mekanisme pertama (Alternatif 1) adalah head diam dan tail bergerak. Pada mekanisme ini, head selalu berada pada indeks 0, sedangkan tail bergerak naik setiap kali dilakukan enqueue. Ketika dequeue dilakukan, elemen pada indeks 0 diambil, kemudian seluruh elemen yang tersisa digeser satu posisi ke kiri dan tail dikurangi satu. Kelebihannya adalah implementasi yang sederhana dan tidak ada ruang array yang terbuang, tetapi kekurangannya adalah proses penggeseran membuat operasi dequeue memiliki kompleksitas O(n).

Mekanisme kedua (Alternatif 2) adalah head bergerak dan tail bergerak. Pada mekanisme ini, head dan tail sama-sama bergerak ke kanan. Ketika dequeue dilakukan, cukup dengan menaikkan nilai head tanpa menggeser elemen, sehingga operasi enqueue dan dequeue sama-sama memiliki kompleksitas O(1). Namun, ruang di depan head yang sudah dikosongkan tidak dapat dipakai kembali, sehingga queue dianggap penuh ketika tail mencapai indeks terakhir meskipun masih terdapat slot kosong di bagian depan array.

Mekanisme ketiga (Alternatif 3) adalah head dan tail berputar atau disebut circular queue. Pada mekanisme ini, array diperlakukan seperti lingkaran sehingga ketika head atau tail melewati indeks terakhir, nilainya kembali ke indeks 0 dengan menggunakan operasi modulo, yaitu tail = (tail + 1) % MAX dan head = (head + 1) % MAX. Queue dinyatakan penuh apabila (tail + 1) % MAX sama dengan head, dan dinyatakan kosong apabila head dan tail bernilai -1. Keunggulannya adalah seluruh slot array dapat dimanfaatkan dan operasi tetap berkompleksitas O(1), sedangkan kekurangannya adalah logika program yang sedikit lebih rumit, terutama dalam penentuan kondisi penuh dan penelusuran elemen.

### B. Kondisi Khusus pada Queue<br/>
Terdapat dua kondisi khusus yang perlu diperhatikan pada queue. Underflow terjadi ketika operasi dequeue dilakukan pada queue yang kosong, sedangkan overflow terjadi ketika operasi enqueue dilakukan pada queue yang sudah penuh. Oleh karena itu, fungsi isEmptyQueue dan isFullQueue perlu dicek terlebih dahulu sebelum operasi dequeue dan enqueue dijalankan.

### C. Penerapan Queue<br/>
Queue banyak digunakan dalam berbagai bidang, antara lain pada antrian proses di sistem operasi (process scheduling), antrian pencetakan (print spooler), buffer data pada komunikasi jaringan, penanganan permintaan pada server, serta algoritma penelusuran graf Breadth First Search (BFS).


## Guided 

### GUIDED 1
#### 1. queue.h

```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif
```

#### 2. queue.cpp

```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```

#### 3. main.cpp

```C++
#include <iostream>
#include "queue-array.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```
Dalam alur eksekusinya pada main.cpp, program dimulai dengan membuat sebuah antrean kosong, kemudian memasukkan tiga angka secara berturut-turut (5, 2, dan 7) sehingga membentuk urutan antrean dengan 5 di posisi paling depan (head) dan 7 di posisi paling belakang (tail). Selanjutnya, program menampilkan seluruh isi antrean beserta jumlah total elemennya, melakukan pengujian pencarian nilai yang ada (2) maupun yang tidak ada (9), lalu menghapus satu elemen dari antrean menggunakan deleteQueue yang secara otomatis mengeluarkan elemen paling depan (5) dan membebaskan memorinya. Pada tahap akhir, program memanggil fungsi delAll untuk menghapus dan mendealokasi seluruh sisa elemen di dalam antrean hingga status antrean kembali kosong sepenuhnya.

### GUIDED 2
#### 1. queue-array.h

```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```

#### 2. queue-array.cpp

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

// NOTE : 
// Implementasi 1 = head diam, tail bergerak (Queue Linear Statis, kerana head nya tetap diam)
// Implementasi 2 = head bergerak, tail bergerak (Queue Linear Dinamis, karena head & tail nya sama-sama bergerak)
// Implementasi 3 = head dan tail berputar (Queue Circular, karena jika udh mentok tapi masih ada space, diputar sehingga tail bisa ada didepan head)

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

//isFull implmenetasi 1
bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

// //isFull implementasi 2
// bool isFull(queue Q){
//     if(Q.head == 0 && Q.tail == MAKSIMAL - 1){
//         return true;
//     } else {
//         return false;
//     }
// }

// //isFull implementasi 3
// bool isFull(queue Q){
//     if((Q.tail + 1) % MAKSIMAL == Q.head){
//         return true;
//     } else {
//         return false;
//     }
// }

void CreateQueue(queue &Q){ //terbentuk queue dengan head = -1 dan tail = -1 
    Q.head = -1;
    Q.tail = -1;
}
 

//enqueue implementasi 1
void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

// //enQueue implementasi 2
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             if(Q.tail == MAKSIMAL - 1){ // penuh semu, geser elemen ke kiri
//                 int selisih = Q.head;
//                 for(int i = Q.head; i <= Q.tail; i++){
//                     Q.nama[i - selisih] = Q.nama[i];
//                 }
//                 Q.tail = Q.tail - selisih;
//                 Q.head = 0;
//             }
//             Q.tail++;
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

// //enQueue implementasi 3
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

//dequeue implementasi 1
void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){ //kalo semua isi queue nya udh dikeluarin, set head & tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

// //dequeue implementasi 2
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         Q.head++;
//         if(Q.head > Q.tail){ //kalo elemennya udh abis (head akan lebih 1 dari tail), maka reset ulang head & tail ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         }
//     }
// }

// //deQueue implementasi 3
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         if(Q.head == Q.tail){ //kalo elemennya tinggal 1, langsungkan saja head & tail nya reset ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         } else {
//             Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
//         }
//     }
// }

//viewQueue implementasi 1 & 2
void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// //viewQueue implementasi 3
// void viewQueue(queue Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         int i = Q.head;
//         int count = 1;
//         while(true){
//             cout << count << ". " << Q.nama[i] << endl;
//             if(i == Q.tail){
//                 break;
//             }
//             i = (i + 1) % MAKSIMAL;
//             count++;
//         }   
//     }
// }
```

#### 3. main.cpp

```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    // deQueue(Q);
    // deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```
Program C++ ini merupakan implementasi struktur data Queue (Antrean) berbasis array dengan kapasitas maksimal 5 elemen yang menerapkan prinsip FIFO (First-In, First-Out). Secara spesifik, kode yang aktif saat ini menggunakan metode Queue Linear Statis, di mana posisi head selalu diam di indeks ke-0 sedangkan tail bergerak maju setiap kali ada data baru yang masuk (enQueue). Ketika data paling depan dihapus (deQueue), seluruh elemen di belakangnya akan digeser maju satu langkah untuk mengisi kekosongan di posisi head. Pada fungsi utama (main.cpp), program menyimulasikan pembuatan antrean kosong, memasukkan 6 nama (di mana nama ke-6 ditolak karena kapasitas array sudah penuh), menampilkan isi antrean, menghapus 4 nama terdepan secara berurutan, lalu menampilkan sisa antrean yang tersisa.

## Unguided 

### 1. Buatlah ADT Queue menggunakan ARRAY sebagai berikut di dalam file “queue.h”, Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 1 (head diam, tail bergerak).

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.tail == 4);   
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];

    for (int i = Q.head; i < Q.tail; i++) {
        Q.info[i] = Q.info[i + 1];
    }

    if (Q.tail == 0) {        
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.tail--;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);  
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);  

    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%208/UNGUIDED/SOAL1/output1.png)

File queue.h berfungsi sebagai header yang mendefinisikan struktur Queue (berisi array info[5] serta penanda indeks head dan tail) beserta deklarasi seluruh prototipe fungsinya. File queue.cpp berisi implementasi logika dari fungsi-fungsi tersebut, menggunakan mekanisme shifting (pergeseran elemen ke kiri) setiap kali operasi dequeue dilakukan agar posisi elemen terdepan (head) selalu tetap berada di indeks ke-0. Sementara itu, main.cpp bertindak sebagai program utama yang menguji alur kerja antrean secara berurutan melalui serangkaian operasi penambahan data (enqueue), penghapusan data (dequeue), serta pencetakan status indeks head, tail, dan isi antrean di setiap langkahnya (printInfo). 

### 2. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 2 (head bergerak, tail bergerak).

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.tail == 4);   
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail++;
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];

    if (Q.head == Q.tail) {    
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head++;           
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%208/UNGUIDED/SOAL2/Output2.png)

Struktur program dibagi menjadi tiga berkas utama: queue.h sebagai header yang mendefinisikan struktur Queue (berisi array info[5] serta penunjuk indeks head dan tail) beserta deklarasi fungsinya, queue.cpp yang berisi logika operasi seperti inisialisasi antrean kosong (createQueue), pengecekan status kosong atau penuh (isEmptyQueue dan isFullQueue), penambahan data di posisi tail (enqueue), penghapusan data dari posisi head dengan menggeser indeks head maju (dequeue), serta penampilan isi antrean (printInfo). Terakhir, main.cpp berfungsi sebagai program utama yang menguji seluruh fungsionalitas tersebut dengan mensimulasikan serangkaian proses penambahan (angka 5, 2, 7, 4) dan penghapusan elemen secara bergantian sambil mencetak perubahan posisi indeks head - tail dan isi antrean di setiap langkahnya

### 3. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 3 (head dan tail berputar).

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head, tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (!isEmptyQueue(Q) && (Q.tail + 1) % 5 == Q.head);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
        return;
    }
    if (isEmptyQueue(Q)) {
        Q.head = 0;
        Q.tail = 0;
    } else {
        Q.tail = (Q.tail + 1) % 5;   
    }
    Q.info[Q.tail] = x;
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];

    if (Q.head == Q.tail) {         
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head = (Q.head + 1) % 5;  
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << " \t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        int i = Q.head;
        while (true) {
            cout << Q.info[i] << " ";
            if (i == Q.tail) break;
            i = (i + 1) % 5;      
        }
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);


    enqueue(Q, 6); printInfo(Q);
    enqueue(Q, 9); printInfo(Q);   
    enqueue(Q, 1); printInfo(Q);
    enqueue(Q, 8); printInfo(Q);   
    enqueue(Q, 3); printInfo(Q);  
    dequeue(Q);    printInfo(Q);   

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Damaoooux/PRAKTIKUM-STRUKTUR-DATA-YUSUF-HIBATULLAH-109082500164/blob/main/MODUL%208/UNGUIDED/SOAL3/Output3.png)

ADT Queue diimplementasikan dengan mekanisme Alternatif 3, yaitu head dan tail berputar (circular queue). Array berukuran 5 diperlakukan seperti lingkaran, sehingga ketika head atau tail sudah mencapai indeks terakhir (indeks 4), nilainya kembali ke indeks 0 menggunakan operasi modulo, yaitu tail = (tail + 1) % 5 pada enqueue dan head = (head + 1) % 5 pada dequeue. Dengan cara ini, slot kosong di depan head yang ditinggalkan oleh proses dequeue dapat dipakai kembali, sehingga seluruh 5 slot array dapat terisi.

Queue dinyatakan kosong apabila head dan tail bernilai -1, dan dinyatakan penuh apabila posisi setelah tail (secara berputar) sama dengan head, yaitu (tail + 1) % 5 == head. Saat enqueue pertama pada queue kosong, head dan tail diatur ke indeks 0. Saat dequeue mengambil elemen terakhir (head sama dengan tail), head dan tail dikembalikan ke -1 sehingga queue kembali kosong. Fungsi printInfo menelusuri elemen dari head sampai tail secara melingkar, sehingga tetap menampilkan isi queue dengan benar meskipun tail sudah berputar ke indeks yang lebih kecil daripada head.

Pada program utama, operasi yang sama dengan Alternatif 2 karena belum ada proses berputar. Perbedaannya baru terlihat setelah ditambahkan beberapa enqueue lagi, di mana tail berputar ke indeks 0, queue dapat terisi penuh (5 elemen), dan enqueue berikutnya ditolak dengan pesan "Queue penuh!". Dengan demikian, Alternatif 3 menggabungkan keunggulan dua mekanisme sebelumnya: dequeue tetap O(1) tanpa penggeseran elemen, dan ruang array dimanfaatkan secara efisien.

## Kesimpulan
Berdasarkan praktikum yang telah dilakukan, ADT Queue berhasil diimplementasikan menggunakan array berukuran 5 dengan tiga mekanisme pengelolaan head dan tail. Queue menerapkan prinsip FIFO (First In First Out), di mana elemen yang pertama masuk melalui operasi enqueue di posisi tail akan menjadi elemen yang pertama keluar melalui operasi dequeue di posisi head.

Hasil percobaan menunjukkan bahwa setiap mekanisme memiliki karakteristik yang berbeda. Alternatif 1 (head diam, tail bergerak) mudah diimplementasikan dan tidak menyisakan ruang terbuang, tetapi operasi dequeue memerlukan penggeseran elemen sehingga berkompleksitas O(n). Alternatif 2 (head bergerak, tail bergerak) membuat dequeue menjadi O(1) karena hanya menaikkan nilai head, namun ruang di depan head tidak dapat dipakai kembali sehingga queue sudah dianggap penuh saat tail mencapai indeks terakhir. Alternatif 3 (head dan tail berputar) mengatasi kedua kekurangan tersebut dengan memanfaatkan operasi modulo, sehingga dequeue tetap O(1) dan seluruh slot array dapat terisi.

Dengan demikian, dapat disimpulkan bahwa circular queue (Alternatif 3) merupakan mekanisme yang paling efisien dari ketiga alternatif untuk implementasi queue berbasis array, meskipun logikanya sedikit lebih kompleks, terutama pada penentuan kondisi penuh dan penelusuran elemen. Praktikum ini juga menunjukkan pentingnya pengecekan kondisi isEmptyQueue dan isFullQueue sebelum operasi dequeue dan enqueue untuk mencegah underflow dan overflow.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
