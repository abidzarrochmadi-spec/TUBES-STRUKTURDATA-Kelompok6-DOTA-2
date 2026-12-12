#include "inventory.h"
#include "ui.h"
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
    cout << " " << C_BOLD << h.namaHero << C_RESET
         << "   Gold: " << C_YELLOW << h.gold << C_RESET
         << "   Slot " << barSlot(h.jumlahItem, MAX_SLOT) << " "
         << h.jumlahItem << "/" << MAX_SLOT
         << " (sisa " << (MAX_SLOT - h.jumlahItem) << ")" << endl << endl;

    const int LEBAR = 18;     // lebar isi satu slot
    const int KOLOM = 3;      // 3 kolom x 2 baris = 6 slot
    string pagar = " +";
    for (int k = 0; k < KOLOM; k++) pagar += string(LEBAR, '-') + "+";

    NodeInventory *p = h.first;
    for (int baris = 0; baris < MAX_SLOT / KOLOM; baris++) {
        NodeInventory *awal = p;
        cout << C_GRAY << pagar << C_RESET << endl;

        // baris 1: nomor slot + nama item
        NodeInventory *q = awal;
        cout << C_GRAY << " |" << C_RESET;
        for (int kol = 0; kol < KOLOM; kol++) {
            string no = angkaKeString(baris * KOLOM + kol + 1);
            if (q != nullptr) {
                cout << C_GREEN << " " << no << ". " << padKanan(q->info.namaItem, LEBAR - 4) << C_RESET;
                q = q->next;
            } else {
                cout << C_GRAY << padKanan(" " + no + ". (kosong)", LEBAR) << C_RESET;
            }
            cout << C_GRAY << "|" << C_RESET;
        }
        cout << endl;

        // baris 2: harga
        q = awal;
        cout << C_GRAY << " |" << C_RESET;
        for (int kol = 0; kol < KOLOM; kol++) {
            if (q != nullptr) {
                cout << C_YELLOW << padKanan("    " + angkaKeString(q->info.harga) + " gold", LEBAR) << C_RESET;
                q = q->next;
            } else {
                cout << string(LEBAR, ' ');
            }
            cout << C_GRAY << "|" << C_RESET;
        }
        cout << endl;

        for (int k = 0; k < KOLOM && p != nullptr; k++) p = p->next;
    }
    cout << C_GRAY << pagar << C_RESET << endl;

    // bentuk list seperti di laporan
    cout << C_GRAY << " List: ";
    for (NodeInventory *r = h.first; r != nullptr; r = r->next)
        cout << "[" << r->info.idItem << ", " << r->info.namaItem << "] - ";
    cout << "NIL" << C_RESET << endl;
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

NodeHero *getNthHero(ListHero L, int n) {
    NodeHero *p = L;
    int i = 1;
    while (p != nullptr && i < n) { p = p->next; i++; }
    return p;
}

void tampilDaftarHero(ListHero L) {
    int no = 1;
    for (NodeHero *p = L; p != nullptr; p = p->next, no++) {
        cout << " " << padKanan(angkaKeString(no) + ".", 4)
             << padKanan(p->info.namaHero, 10)
             << "Gold " << C_YELLOW << padKanan(angkaKeString(p->info.gold), 7) << C_RESET
             << "Slot " << barSlot(p->info.jumlahItem, MAX_SLOT) << " "
             << p->info.jumlahItem << "/" << MAX_SLOT << endl;
    }
}
