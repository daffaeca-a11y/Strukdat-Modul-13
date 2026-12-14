#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return (L.first == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil);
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
    if (Q != Nil) {
        Q->info = P;
        CreateListAnak(Q->lanak);
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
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
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (ListEmpty(L) || P == L.first || P == Nil) {
        return Nil;
    }
    address Q = L.first;
    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }
    return Q;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (ListEmptyAnak(Lanak) || P == Lanak.first || P == Nil) {
        return Nil;
    }
    address_anak Q = Lanak.first;
    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }
    if (Q != Nil && P->info == X) {
        return Q;
    }
    return Nil;
}

void insertFirst(listinduk &L, address P) {
    if (P != Nil) {
        if (ListEmpty(L)) {
            L.first = P;
            L.last = P;
        } else {
            P->next = L.first;
            L.first->prev = P;
            L.first = P;
        }
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P != Nil && Prec != Nil) {
        if (Prec == L.last) {
            insertLast(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLast(listinduk &L, address P) {
    if (P != Nil) {
        if (ListEmpty(L)) {
            L.first = P;
            L.last = P;
        } else {
            P->prev = L.last;
            L.last->next = P;
            L.last = P;
        }
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P != Nil) {
        if (ListEmptyAnak(L)) {
            L.first = P;
            L.last = P;
        } else {
            P->next = L.first;
            L.first->prev = P;
            L.first = P;
        }
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P != Nil && Prec != Nil) {
        if (Prec == L.last) {
            insertLastAnak(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P != Nil) {
        if (ListEmptyAnak(L)) {
            L.first = P;
            L.last = P;
        } else {
            P->prev = L.last;
            L.last->next = P;
            L.last = P;
        }
    }
}

void delFirst(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (!ListEmpty(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (!ListEmpty(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            delLast(L, P);
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P != Nil) {
        address_anak PA;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, PA);
            dealokasiAnak(PA);
        }
        if (P == L.first) {
            delFirst(L, P);
        } else if (P == L.last) {
            delLast(L, P);
        } else {
            address Prec = P->prev;
            delAfter(L, P, Prec);
        }
        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    } else {
        P = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (!ListEmptyAnak(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (!ListEmptyAnak(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            delLastAnak(L, P);
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = Nil;
            P->prev = Nil;
        }
    } else {
        P = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P != Nil) {
        if (P == L.first) {
            delFirstAnak(L, P);
        } else if (P == L.last) {
            delLastAnak(L, P);
        } else {
            address_anak Prec = P->prev;
            delAfterAnak(L, P, Prec);
        }
        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
    } else {
        address P = L.first;
        while (P != Nil) {
            cout << "Induk: " << P->info << " -> Anak: ";
            printInfoAnak(P->lanak);
            cout << endl;
            P = P->next;
        }
    }
}

int nbList(listinduk L) {
    int count = 0;
    address P = L.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(kosong)";
    } else {
        address_anak P = Lanak.first;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
    }
}

int nbListAnak(listanak Lanak) {
    int count = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

void delAll(listinduk &L) {
    address P;
    address_anak PA;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, PA);
            dealokasiAnak(PA);
        }
        dealokasi(P);
    }
}