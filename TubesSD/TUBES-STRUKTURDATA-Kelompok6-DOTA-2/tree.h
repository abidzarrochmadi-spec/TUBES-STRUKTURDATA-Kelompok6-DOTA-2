#ifndef TREE_H
#define TREE_H

#include "types.h"

// Tree katalog shop (representasi child-sibling)
struct NodeTree {
    bool isItem;          // false = kategori / root, true = item
    string kategori;      // nama kategori (untuk node kategori)
    Item item;            // data item (untuk node item)
    NodeTree *child;
    NodeTree *sibling;
};
typedef NodeTree *addressTree;

addressTree createNodeKategori(string nama);
addressTree createNodeItem(Item x);

void insertKategori(addressTree root, string nama);
bool insertItem(addressTree root, Item x);

addressTree searchKategori(addressTree root, string nama);
addressTree searchItemById(addressTree p, int id);
addressTree searchItemByNama(addressTree p, string nama);
addressTree cariItemKatalog(addressTree root, string keyword); // ID atau nama

void preOrder(addressTree p, int depth);   // Root-Left-Right
void inOrder(addressTree p, int depth);    // Left-Root-Right
void postOrder(addressTree p, int depth);  // Left-Right-Root

bool tampilPerKategori(addressTree root, string kategori);
void tampilDaftarKategori(addressTree root);

void isiDataAwalKatalog(addressTree &root);

#endif
