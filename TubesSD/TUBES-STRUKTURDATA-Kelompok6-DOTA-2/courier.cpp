#include "courier.h"
#include <iostream>
using namespace std;

void createListCourier(ListCourier &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyCourier(ListCourier L) {
    return L.first == nullptr;
}

int hitungCourier(ListCourier L) {
    int n = 0;
    NodeCourier *p = L.first;
    while (p != nullptr) { n++; p = p->next; }
    return n;
}

NodeCourier *allocCourier(Permintaan x) {
    NodeCourier *p = new NodeCourier;
    p->info = x;
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}

void insertSorted(ListCourier &L, Permintaan x) {
    NodeCourier *baru = allocCourier(x);

    if (L.first == nullptr) {                       // list kosong
        L.first = baru;
        L.last = baru;
        return;
    }
    if (x.estimasiWaktu < L.first->info.estimasiWaktu) {   // sisip di depan
        baru->next = L.first;
        L.first->prev = baru;
        L.first = baru;
        return;
    }
    NodeCourier *q = L.first;                       // sisip di tengah / belakang
    while (q->next != nullptr && q->next->info.estimasiWaktu <= x.estimasiWaktu)
        q = q->next;
    baru->next = q->next;
    baru->prev = q;
    if (q->next != nullptr) q->next->prev = baru;
    else L.last = baru;
    q->next = baru;
}

void deleteCourierNode(ListCourier &L, NodeCourier *p) {
    if (p->prev != nullptr) p->prev->next = p->next;
    else L.first = p->next;
    if (p->next != nullptr) p->next->prev = p->prev;
    else L.last = p->prev;
    delete p;
}

bool deleteFirstCourier(ListCourier &L, Permintaan &out) {
    if (L.first == nullptr) return false;
    out = L.first->info;
    deleteCourierNode(L, L.first);
    return true;
}

NodeCourier *getNthCourier(ListCourier L, int n) {
    NodeCourier *p = L.first;
    int i = 1;
    while (p != nullptr && i < n) { p = p->next; i++; }
    return p;
}

static void cetakPermintaan(int no, NodeCourier *p) {
    cout << no << ". " << p->info.item.namaItem
         << " -> " << p->info.namaHero
         << " (estimasi " << p->info.estimasiWaktu << " detik)" << endl;
}

void cariCourier(ListCourier L, string keyword) {
    bool ketemu = false;
    int no = 1;
    for (NodeCourier *p = L.first; p != nullptr; p = p->next, no++) {
        if (mengandung(p->info.item.namaItem, keyword) || mengandung(p->info.namaHero, keyword)) {
            cetakPermintaan(no, p);
            ketemu = true;
        }
    }
    if (!ketemu) cout << "Permintaan tidak ditemukan." << endl;
}

void tampilDepanKeBelakang(ListCourier L) {
    if (L.first == nullptr) { cout << "Antrian courier kosong." << endl; return; }
    cout << "Antrian courier (depan -> belakang):" << endl;
    int no = 1;
    for (NodeCourier *p = L.first; p != nullptr; p = p->next, no++)
        cetakPermintaan(no, p);
}

void tampilBelakangKeDepan(ListCourier L) {
    if (L.last == nullptr) { cout << "Antrian courier kosong." << endl; return; }
    cout << "Antrian courier (belakang -> depan):" << endl;
    int no = hitungCourier(L);
    for (NodeCourier *p = L.last; p != nullptr; p = p->prev, no--)
        cetakPermintaan(no, p);
}
