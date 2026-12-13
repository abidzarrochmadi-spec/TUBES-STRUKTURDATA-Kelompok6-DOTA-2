#ifndef INVENTORY_H
#define INVENTORY_H

#include "types.h"

const int MAX_SLOT = 6;

// Singly Linked List untuk inventory hero
struct NodeInventory {
    Item info;
    NodeInventory *next;
};

struct Hero {
    string namaHero;
    int gold;
    int jumlahItem;
    NodeInventory *first;
};

// Daftar hero (juga berupa linked list, tanpa array)
struct NodeHero {
    Hero info;
    NodeHero *next;
};
typedef NodeHero *ListHero;

// --- Operasi inventory ---
bool cekSlotTersedia(Hero h);
bool insertItemInventory(Hero &h, Item x);                       // ditolak jika penuh
NodeInventory *searchInventory(Hero h, string keyword);          // ID atau nama
bool hapusItemInventory(Hero &h, NodeInventory *target, Item &out);
void tampilInventory(Hero h);

// --- Operasi daftar hero ---
void tambahHero(ListHero &L, string nama, int gold);
NodeHero *cariHero(ListHero L, string nama);
NodeHero *getNthHero(ListHero L, int n);   // n mulai dari 1
void tampilDaftarHero(ListHero L);

#endif
