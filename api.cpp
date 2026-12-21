// Jembatan web <-> kode C++ (file lain tidak diubah)
#include <iostream>
#include <sstream>
#include "tree.h"
#include "courier.h"
#include "inventory.h"
using namespace std;

// fungsi dari main.cpp
void beliItem(addressTree root, ListCourier &courier, ListHero heroes);
void kirimItem(ListCourier &courier, ListHero heroes);
void batalkanPengiriman(ListCourier &courier, ListHero heroes);
void jualItem(ListHero heroes);
void isiDataHero(ListHero &L);

static addressTree katalog = nullptr;
static ListCourier courier;
static ListHero heroes = nullptr;
static string hasil;

extern "C" {
void mulai() {
    isiDataAwalKatalog(katalog);
    createListCourier(courier);
    isiDataHero(heroes);
}

// aksi: 1 beli, 2 kirim, 3 batal, 4 jual, 5-7 traversal. input = isian keyboard
const char *aksi(int a, const char *input) {
    istringstream in(input);
    ostringstream out;
    streambuf *lamaIn = cin.rdbuf(in.rdbuf());
    streambuf *lamaOut = cout.rdbuf(out.rdbuf());
    if (a == 1) beliItem(katalog, courier, heroes);
    if (a == 2) kirimItem(courier, heroes);
    if (a == 3) batalkanPengiriman(courier, heroes);
    if (a == 4) jualItem(heroes);
    if (a == 5) preOrder(katalog, 0);
    if (a == 6) inOrder(katalog, 0);
    if (a == 7) postOrder(katalog, 0);
    cin.rdbuf(lamaIn);
    cout.rdbuf(lamaOut);
    cin.clear();
    hasil = out.str();
    return hasil.c_str();
}

const char *data() {
    ostringstream o;
    o << "{\"cats\":[";
    for (addressTree k = katalog->child; k; k = k->sibling) {
        o << "{\"name\":\"" << k->kategori << "\",\"items\":[";
        for (addressTree i = k->child; i; i = i->sibling)
            o << "{\"id\":" << i->item.idItem << ",\"name\":\"" << i->item.namaItem
              << "\",\"price\":" << i->item.harga << "}" << (i->sibling ? "," : "");
        o << "]}" << (k->sibling ? "," : "");
    }
    o << "],\"heroes\":{";
    for (NodeHero *h = heroes; h; h = h->next) {
        o << "\"" << h->info.namaHero << "\":{\"gold\":" << h->info.gold << ",\"inv\":[";
        for (NodeInventory *p = h->info.first; p; p = p->next)
            o << "{\"id\":" << p->info.idItem << ",\"name\":\"" << p->info.namaItem << "\"}" << (p->next ? "," : "");
        o << "]}" << (h->next ? "," : "");
    }
    o << "},\"queue\":[";
    for (NodeCourier *p = courier.first; p; p = p->next)
        o << "{\"name\":\"" << p->info.item.namaItem << "\",\"hero\":\"" << p->info.namaHero
          << "\",\"time\":" << p->info.estimasiWaktu << "}" << (p->next ? "," : "");
    o << "]}";
    hasil = o.str();
    return hasil.c_str();
}
}
