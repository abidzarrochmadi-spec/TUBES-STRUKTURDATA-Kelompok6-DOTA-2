#ifndef COURIER_H
#define COURIER_H

#include "types.h"

// Doubly Linked List untuk antrian pengiriman courier
struct NodeCourier {
    Permintaan info;
    NodeCourier *prev;
    NodeCourier *next;
};

struct ListCourier {
    NodeCourier *first;
    NodeCourier *last;
};

void createListCourier(ListCourier &L);
bool isEmptyCourier(ListCourier L);
int hitungCourier(ListCourier L);

NodeCourier *allocCourier(Permintaan x);
void insertSorted(ListCourier &L, Permintaan x);          // prioritas: estimasi tercepat di depan
bool deleteFirstCourier(ListCourier &L, Permintaan &out); // proses pengiriman
bool deleteLastCourier(ListCourier &L, Permintaan &out);  // proses dari belakang (urutan dibalik)
void deleteCourierNode(ListCourier &L, NodeCourier *p);   // batalkan permintaan
NodeCourier *getNthCourier(ListCourier L, int n);         // n mulai dari 1

void cariCourier(ListCourier L, string keyword);          // nama item atau hero tujuan
void tampilDepanKeBelakang(ListCourier L);
void tampilBelakangKeDepan(ListCourier L);

#endif
