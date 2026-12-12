#include "inventory.h"
#include <iostream>
using namespace std;

bool cekSlotTersedia(Hero h) {
    return h.jumlahItem < MAX_SLOT;
}

bool insertItemInventory(Hero &h, Item x) {
    if (!cekSlotTersedia(h)) return false;

    NodeInventory *baru = new NodeInventory;
    baru->info = x;
    baru->next = nullptr;

    if (h.first == nullptr) {
        h.first = baru;
    } else {
        NodeInventory *q = h.first;
        while (q->next != nullptr) q = q->next;
        q->next = baru;
    }
    h.jumlahItem++;
    return true;
}

NodeInventory *searchInventory(Hero h, string keyword) {
    bool byId = isNumber(keyword);
    int id = byId ? stoi(keyword) : 0;
    for (NodeInventory *p = h.first; p != nullptr; p = p->next) {
        if (byId ? (p->info.idItem == id) : mengandung(p->info.namaItem, keyword))
            return p;
    }
    return nullptr;
}

bool hapusItemInventory(Hero &h, NodeInventory *target, Item &out) {
    if (h.first == nullptr || target == nullptr) return false;
    out = target->info;
    if (h.first == target) {
        h.first = target->next;
    } else {
        NodeInventory *q = h.first;
        while (q != nullptr && q->next != target) q = q->next;
        if (q == nullptr) return false;
        q->next = target->next;
    }
    delete target;
    h.jumlahItem--;
    return true;
}

void tampilInventory(Hero h) {
    cout << "Inventory " << h.namaHero << " | Gold: " << h.gold
         << " | Slot: " << h.jumlahItem << "/" << MAX_SLOT
         << " (sisa " << (MAX_SLOT - h.jumlahItem) << ")" << endl;
    if (h.first == nullptr) {
        cout << "   (inventory kosong)" << endl;
        return;
    }
    cout << "   ";
    for (NodeInventory *p = h.first; p != nullptr; p = p->next) {
        cout << "[" << p->info.idItem << ", " << p->info.namaItem << ", "
             << p->info.kategori << ", " << p->info.harga << "] - ";
    }
    cout << "NIL" << endl;
}

void tambahHero(ListHero &L, string nama, int gold) {
    NodeHero *baru = new NodeHero;
    baru->info.namaHero = nama;
    baru->info.gold = gold;
    baru->info.jumlahItem = 0;
    baru->info.first = nullptr;
    baru->next = nullptr;
    if (L == nullptr) {
        L = baru;
    } else {
        NodeHero *q = L;
        while (q->next != nullptr) q = q->next;
        q->next = baru;
    }
}

NodeHero *cariHero(ListHero L, string nama) {
    for (NodeHero *p = L; p != nullptr; p = p->next)
        if (toLower(p->info.namaHero) == toLower(nama)) return p;
    return nullptr;
}

void tampilDaftarHero(ListHero L) {
    cout << "Hero tersedia: ";
    for (NodeHero *p = L; p != nullptr; p = p->next) {
        cout << p->info.namaHero;
        if (p->next != nullptr) cout << ", ";
    }
    cout << endl;
}
