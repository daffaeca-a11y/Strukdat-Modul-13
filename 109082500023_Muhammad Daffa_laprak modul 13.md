# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Muhammad Daffa Sha'ib Nandana - 109082500023</p>

## Dasar Teori
Multi List merupakan sekumpulan list yang berbeda yang memiliki suatu keterhubungan satu sama lain. Tiap elemen dalam multi link list dapat membentuk list sendiri.Biasanya ada yang bersifat sebagai list induk dan list anak . 


## Guided

## 1. Multilist.h

#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL
typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delp(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif

##### Output 1
![Screenshot Output Guided 1_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20guided%20modul%2013.jpeg

File header multilist.h berisi kerangka Abstract Data Type (ADT) untuk struktur data Multi Linked List dengan konsep doubly linked list pada list induk maupun list anaknya. Bagian atasnya memakai include guard (#ifndef sampai #endif) agar compiler tidak membaca file dua kali, mendefinisikan Nil sebagai pengganti NULL, serta membuat alias boolean, infotypeinduk, infotypeanak, address, dan address_anak. Struktur utamanya terdiri dari elemen_list_anak yang menyimpan data beserta pointer next dan prev di dalam listanak (first dan last), sedangkan elemen_list_induk menyimpan data induk, pointer next dan prev, serta field lanak bertipe listanak di dalam listinduk supaya tiap elemen induk memiliki daftar anaknya sendiri.

## 2. Multilist.cpp

#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return L.first == Nil;
}

boolean ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    Q->info = P;
    CreateListAnak(Q->lanak);
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil && P->info != X) {
        P = P->next;
    }
    return P;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil && P->info != X) {
        P = P->next;
    }
    return P;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil && Q != P) {
        Q = Q->next;
    }
    return Q != Nil;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil && Q != P) {
        Q = Q->next;
    }
    return Q != Nil;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) return Nil;
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (P == Nil || P == Lanak.first || P->info != X) return Nil;
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec == L.last) {
        insertLast(L, P);
    } else if (Prec != Nil) {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        insertFirst(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else if (Prec != Nil) {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        insertFirstAnak(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
    } else if (Prec->next == L.last) {
        delLast(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delp(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P != Nil) {
        address_anak PA;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, PA);
            dealokasiAnak(PA);
        }
        if (P == L.first) delFirst(L, P);
        else if (P == L.last) delLast(L, P);
        else delAfter(L, P, P->prev);
        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
    } else if (Prec->next == L.last) {
        delLastAnak(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P != Nil) {
        if (P == L.first) delFirstAnak(L, P);
        else if (P == L.last) delLastAnak(L, P);
        else delAfterAnak(L, P, P->prev);
        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    address P = L.first;
    while (P != Nil) {
        cout << "Induk " << P->info << " -> Anak: ";
        printInfoAnak(P->lanak);
        cout << endl;
        P = P->next;
    }
}

int nbList(listinduk L) {
    int n = 0;
    for (address P = L.first; P != Nil; P = P->next) n++;
    return n;
}

void printInfoAnak(listanak Lanak) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info << " ";
        P = P->next;
    }
}

int nbListAnak(listanak Lanak) {
    int n = 0;
    for (address_anak P = Lanak.first; P != Nil; P = P->next) n++;
    return n;
}

void delAll(listinduk &L) {
    while (!ListEmpty(L)) {
        delp(L, L.first->info);
    }
}

##### Output 2
![Screenshot Output Guided 1_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20guided%20modul%2013.jpeg

File multilist.cpp mengimplementasikan seluruh fungsi dan prosedur dari header multilist.h untuk mengelola struktur Multi Linked List dua arah. Bagian awalnya dimulai dengan ListEmpty dan CreateList (beserta versi anaknya) untuk mengecek dan menginisialisasi pointer first serta last agar bernilai Nil. Fungsi alokasi memesan node induk baru sekaligus memanggil CreateListAnak supaya setiap induk langsung punya wadah list anak yang kosong, sedangkan alokasiAnak membuat node anak dan dealokasi menghapus node dari memori. Untuk pencarian data, findElm menelusuri node berdasarkan nilai X, fFindElm mengecek keberadaan alamat node, dan findBefore mengambil pointer prev dari elemen target.

## 3. Main.cpp

#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(3));
    insertAfter(L, alokasi(2), findElm(L, 1));

    address P = findElm(L, 1);
    insertFirstAnak(P->lanak, alokasiAnak(10));
    insertLastAnak(P->lanak, alokasiAnak(30));
    insertAfterAnak(P->lanak, alokasiAnak(20), findElm(P->lanak, 10));

    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(40));

    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << endl;

    delPAnak(findElm(L, 1)->lanak, 20);
    delp(L, 3);

    cout << "\nSetelah hapus:" << endl;
    printInfo(L);

    delAll(L);
    return 0;
}

##### Output 3
![Screenshot Output Guided 1_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20guided%20modul%2013.jpeg

File main.cpp ini berfungsi sebagai program utama untuk menguji operasi Multi Linked List dari header multilist.h. Di dalam fungsi main, program mendeklarasikan list induk L dan menginisialisasinya memakai CreateList(L), lalu memasukkan data induk bernilai 1, 3, dan 2 menggunakan insertFirst, insertLast, dan insertAfter sehingga urutannya menjadi 1, 2, dan 3. Setelah itu, program mencari alamat induk 1 lewat findElm untuk mengisi list anaknya dengan nilai 10, 20, dan 30, serta mencari induk 3 untuk menambahkan elemen anak bernilai 40.


## Unguided

### 1. Circularlist.h

#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif

##### Output 1
![Screenshot Output Unguided 1_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20unguided%20modul%2013.jpeg

Kode ini adalah file header (.h) C++ yang berisi kerangka Abstract Data Type (ADT) untuk struktur data Circular Single Linked List penyimpan data mahasiswa. Bagian atasnya menggunakan include guard (#ifndef sampai #endif) supaya file tidak terbaca dua kali saat dikompilasi, lalu memanggil library standar dan mendefinisikan Nil sebagai pengganti NULL. Struktur datanya terdiri dari struct mahasiswa (nama, NIM, jenis kelamin, dan IPK) dengan alias infotype, struct ElmList sebagai node penyimpan data dan pointer next dengan alias address, serta struct List yang menyimpan pointer First sebagai penunjuk elemen awal.

### 2. Circularlist.cpp

#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (P != Nil) {
        if (L.First == Nil) {
            L.First = P;
            P->next = L.First;
        } else {
            address Q = L.First;
            while (Q->next != L.First) {
                Q = Q->next;
            }
            P->next = L.First;
            Q->next = P;
            L.First = P;
        }
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (P != Nil) {
        if (L.First == Nil) {
            L.First = P;
            P->next = L.First;
        } else if (Prec != Nil) {
            P->next = Prec->next;
            Prec->next = P;
        }
    }
}

void insertLast(List &L, address P) {
    if (P != Nil) {
        if (L.First == Nil) {
            L.First = P;
            P->next = L.First;
        } else {
            address Q = L.First;
            while (Q->next != L.First) {
                Q = Q->next;
            }
            Q->next = P;
            P->next = L.First;
        }
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First != Nil) {
        P = L.First;
        if (P->next == L.First) {
            L.First = Nil;
            P->next = Nil;
        } else {
            address Q = L.First;
            while (Q->next != L.First) {
                Q = Q->next;
            }
            L.First = P->next;
            Q->next = L.First;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First != Nil && Prec != Nil) {
        P = Prec->next;
        if (P == L.First && P->next == L.First) {
            L.First = Nil;
            P->next = Nil;
        } else {
            if (P == L.First) {
                L.First = P->next;
            }
            Prec->next = P->next;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First != Nil) {
        if (L.First->next == L.First) {
            P = L.First;
            L.First = Nil;
            P->next = Nil;
        } else {
            address Q = L.First;
            while (Q->next->next != L.First) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = L.First;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First != Nil) {
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl << endl;
            P = P->next;
        } while (P != L.First);
    }
}

##### Output 2
![Screenshot Output Unguided 2_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20unguided%20modul%2013.jpeg

File circularlist.cpp mengimplementasikan seluruh fungsi dan prosedur yang dideklarasikan pada header circularlist.h. Bagian awalnya dimulai dengan createList untuk mengosongkan list dengan mengarahkan L.First ke Nil, diikuti alokasi guna memesan memori node baru berisi data x serta dealokasi untuk menghapus node P dari memori. Untuk penambahan data, prosedur insertFirst dan insertLast sama-sama memakai pointer bantu Q agar bisa menelusuri list sampai elemen terakhir dan menjaga pointer next tetap terhubung melingkar ke L.First, sedangkan insertAfter langsung menyisipkan node baru tepat setelah Prec.

### 3. Main.cpp

#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'l', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    printInfo(L);
    return 0;
}

##### Output 3
![Screenshot Output Unguided 3_1] https://github.com/daffaeca-a11y/Strukdat-Modul-13/blob/main/output%20unguided%20modul%2013.jpeg

File main.cpp ini berfungsi sebagai program utama untuk menguji operasi dasar pada circularlist.h. Di bagian atas terdapat fungsi bantu createData yang memasukkan parameter nama, NIM, jenis kelamin, dan IPK ke dalam variabel infotype, lalu memanggil alokasi untuk mengembalikan alamat node baru. Masuk ke fungsi main, program mendeklarasikan variabel list beserta pointer bantu P1 dan P2, lalu menginisialisasi list L dengan createList(L).

## Kesimpulan
Ketiga file tersebut membentuk satu program C++ utuh yang menerapkan struktur data Circular Single Linked List untuk mengelola data mahasiswa memakai konsep Abstract Data Type (ADT). File circularlist.h mendefinisikan struktur node serta deklarasi operasi dasar, sedangkan circularlist.cpp mengisi logika alokasi memori, penyisipan, penghapusan, pencarian, dan penampilan data dengan pointer elemen terakhir yang menunjuk balik ke First. File main.cpp menguji fungsi-fungsi tersebut dengan memasukkan beberapa data mahasiswa, mencari posisi NIM tertentu lewat findElm, lalu menyisipkan data pelengkap memakai insertAfter hingga printInfo menampilkan seluruh isi list berurutan dari NIM 01 sampai 08.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN. 
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.

