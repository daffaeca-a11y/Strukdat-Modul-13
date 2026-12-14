#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);

    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);

    address cariInduk = findElm(L, 10);
    if (cariInduk != Nil) {
        insertFirstAnak(cariInduk->lanak, alokasiAnak(101));
        insertLastAnak(cariInduk->lanak, alokasiAnak(103));
        address_anak PA1 = findElm(cariInduk->lanak, 101);
        insertAfterAnak(cariInduk->lanak, alokasiAnak(102), PA1);
    }

    cariInduk = findElm(L, 30);
    if (cariInduk != Nil) {
        insertLastAnak(cariInduk->lanak, alokasiAnak(301));
        insertLastAnak(cariInduk->lanak, alokasiAnak(302));
    }

    cout << "Data awal Multi Linked List:" << endl;
    printInfo(L);
    cout << "Jumlah elemen induk: " << nbList(L) << endl;

    cariInduk = findElm(L, 10);
    if (cariInduk != Nil) {
        cout << "Jumlah anak induk 10: " << nbListAnak(cariInduk->lanak) << endl;
        delPAnak(cariInduk->lanak, 102);
    }

    cout << "\nSetelah menghapus anak 102 pada induk 10:" << endl;
    printInfo(L);

    delP(L, 30);
    cout << "\nSetelah menghapus induk 30 beserta seluruh anaknya:" << endl;
    printInfo(L);

    delAll(L);
    cout << "\nSetelah delAll:" << endl;
    printInfo(L);

    return 0;
}