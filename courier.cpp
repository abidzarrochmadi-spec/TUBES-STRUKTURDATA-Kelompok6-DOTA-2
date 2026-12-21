#include "courier.h"
#include "ui.h"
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

<<<<<<< HEAD
bool deleteLastCourier(ListCourier &L, Permintaan &out) {
    if (L.last == nullptr) return false;
    out = L.last->info;
    deleteCourierNode(L, L.last);
    return true;
}

=======
>>>>>>> d425d57c37791845fa6cb1c463a41a112a1ddbfa
NodeCourier *getNthCourier(ListCourier L, int n) {
    NodeCourier *p = L.first;
    int i = 1;
    while (p != nullptr && i < n) { p = p->next; i++; }
    return p;
}

static void headerTabel() {
    cout << C_BOLD << " " << padKanan("No", 4) << padKanan("Item", 24)
         << padKanan("Hero tujuan", 18) << "Estimasi" << C_RESET << endl;
    garis(56, '-');
}

static void cetakPermintaan(int no, NodeCourier *p) {
    bool terdepan = (p->prev == nullptr);
    cout << (terdepan ? C_GREEN : "") << " "
         << padKanan(angkaKeString(no), 4)
         << padKanan(p->info.item.namaItem, 24)
         << padKanan(p->info.namaHero, 18)
         << p->info.estimasiWaktu << " detik"
         << (terdepan ? "  <- berikutnya" : "") << C_RESET << endl;
}

void cariCourier(ListCourier L, string keyword) {
    bool ketemu = false;
    int no = 1;
    headerTabel();
    for (NodeCourier *p = L.first; p != nullptr; p = p->next, no++) {
        if (mengandung(p->info.item.namaItem, keyword) || mengandung(p->info.namaHero, keyword)) {
            cetakPermintaan(no, p);
            ketemu = true;
        }
    }
    if (!ketemu) gagal("Permintaan tidak ditemukan.");
}

void tampilDepanKeBelakang(ListCourier L) {
    if (L.first == nullptr) { peringatan("Antrian courier kosong."); return; }
    info("Urutan: depan -> belakang");
    headerTabel();
    int no = 1;
    for (NodeCourier *p = L.first; p != nullptr; p = p->next, no++)
        cetakPermintaan(no, p);
}

void tampilBelakangKeDepan(ListCourier L) {
    if (L.last == nullptr) { peringatan("Antrian courier kosong."); return; }
    info("Urutan: belakang -> depan");
    headerTabel();
    int no = hitungCourier(L);
    for (NodeCourier *p = L.last; p != nullptr; p = p->prev, no--)
        cetakPermintaan(no, p);
}
