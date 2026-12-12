#include "tree.h"
#include <iostream>
using namespace std;

addressTree createNodeKategori(string nama) {
    addressTree p = new NodeTree;
    p->isItem = false;
    p->kategori = nama;
    p->item = Item{0, "", "", 0, ""};
    p->child = nullptr;
    p->sibling = nullptr;
    return p;
}

addressTree createNodeItem(Item x) {
    addressTree p = new NodeTree;
    p->isItem = true;
    p->kategori = x.kategori;
    p->item = x;
    p->child = nullptr;
    p->sibling = nullptr;
    return p;
}

void insertKategori(addressTree root, string nama) {
    addressTree baru = createNodeKategori(nama);
    if (root->child == nullptr) {
        root->child = baru;
    } else {
        addressTree q = root->child;
        while (q->sibling != nullptr) q = q->sibling;
        q->sibling = baru;
    }
}

addressTree searchKategori(addressTree root, string nama) {
    addressTree q = root->child;
    while (q != nullptr) {
        if (toLower(q->kategori) == toLower(nama)) return q;
        q = q->sibling;
    }
    return nullptr;
}

bool insertItem(addressTree root, Item x) {
    addressTree kat = searchKategori(root, x.kategori);
    if (kat == nullptr) return false;
    addressTree baru = createNodeItem(x);
    if (kat->child == nullptr) {
        kat->child = baru;
    } else {
        addressTree q = kat->child;
        while (q->sibling != nullptr) q = q->sibling;
        q->sibling = baru;
    }
    return true;
}

addressTree searchItemById(addressTree p, int id) {
    if (p == nullptr) return nullptr;
    if (p->isItem && p->item.idItem == id) return p;
    addressTree hasil = searchItemById(p->child, id);
    if (hasil != nullptr) return hasil;
    return searchItemById(p->sibling, id);
}

addressTree searchItemByNama(addressTree p, string nama) {
    if (p == nullptr) return nullptr;
    if (p->isItem && mengandung(p->item.namaItem, nama)) return p;
    addressTree hasil = searchItemByNama(p->child, nama);
    if (hasil != nullptr) return hasil;
    return searchItemByNama(p->sibling, nama);
}

addressTree cariItemKatalog(addressTree root, string keyword) {
    if (isNumber(keyword)) return searchItemById(root, stoi(keyword));
    return searchItemByNama(root, keyword);
}

static void cetakNode(addressTree p, int depth) {
    for (int i = 0; i < depth; i++) cout << "   ";
    if (p->isItem) {
        cout << "- [" << p->item.idItem << "] " << p->item.namaItem
             << " (" << p->item.harga << " gold) : " << p->item.efek << endl;
    } else if (depth == 0) {
        cout << p->kategori << " (root)" << endl;
    } else {
        cout << "+ " << p->kategori << endl;
    }
}

void preOrder(addressTree p, int depth) {
    if (p == nullptr) return;
    cetakNode(p, depth);
    preOrder(p->child, depth + 1);
    preOrder(p->sibling, depth);
}

void inOrder(addressTree p, int depth) {
    if (p == nullptr) return;
    inOrder(p->child, depth + 1);
    cetakNode(p, depth);
    inOrder(p->sibling, depth);
}

void postOrder(addressTree p, int depth) {
    if (p == nullptr) return;
    postOrder(p->child, depth + 1);
    postOrder(p->sibling, depth);
    cetakNode(p, depth);
}

bool tampilPerKategori(addressTree root, string kategori) {
    addressTree kat = searchKategori(root, kategori);
    if (kat == nullptr) return false;
    cout << "Kategori: " << kat->kategori << endl;
    addressTree q = kat->child;
    if (q == nullptr) cout << "   (kosong)" << endl;
    while (q != nullptr) {
        cetakNode(q, 1);
        q = q->sibling;
    }
    return true;
}

void tampilDaftarKategori(addressTree root) {
    cout << "Kategori: ";
    addressTree q = root->child;
    while (q != nullptr) {
        cout << q->kategori;
        if (q->sibling != nullptr) cout << ", ";
        q = q->sibling;
    }
    cout << endl;
}

void isiDataAwalKatalog(addressTree &root) {
    root = createNodeKategori("Item Shop");
    insertKategori(root, "Consumables");
    insertKategori(root, "Attributes");
    insertKategori(root, "Armor");
    insertKategori(root, "Weapons");
    insertKategori(root, "Equipment");

    insertItem(root, Item{1,  "Tango",              "Consumables", 90,   "Memulihkan HP dengan memakan pohon"});
    insertItem(root, Item{2,  "Clarity",            "Consumables", 50,   "Memulihkan mana"});
    insertItem(root, Item{3,  "Healing Salve",      "Consumables", 110,  "Memulihkan HP secara bertahap"});
    insertItem(root, Item{4,  "Iron Branch",        "Attributes",  50,   "+1 semua atribut"});
    insertItem(root, Item{5,  "Ring of Protection", "Armor",       175,  "+2 armor"});
    insertItem(root, Item{6,  "Chainmail",          "Armor",       550,  "+5 armor"});
    insertItem(root, Item{7,  "Blades of Attack",   "Weapons",     450,  "+9 damage"});
    insertItem(root, Item{8,  "Broadsword",         "Weapons",     1000, "+18 damage"});
    insertItem(root, Item{9,  "Boots of Speed",     "Equipment",   500,  "+45 movement speed"});
    insertItem(root, Item{10, "Gloves of Haste",    "Equipment",   450,  "+20 attack speed"});
}
