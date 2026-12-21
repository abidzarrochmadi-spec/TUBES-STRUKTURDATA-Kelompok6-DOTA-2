#include <iostream>
#include "types.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"
#include "ui.h"
#include "fitur.h"
using namespace std;

// ===== Menu =====
void menuKatalog(addressTree root) {
    info("1. Pre-order  2. In-order  3. Post-order  4. Per kategori");
    int m = bacaInt("Pilih");
    if (m == 1) preOrder(root, 0);
    else if (m == 2) inOrder(root, 0);
    else if (m == 3) postOrder(root, 0);
    else if (m == 4) {
        tampilDaftarKategori(root);
        if (!tampilPerKategori(root, bacaString("Nama kategori"))) gagal("Kategori tidak ditemukan.");
    } else gagal("Pilihan tidak valid.");
}

void menuAntrian(ListCourier courier) {
    info("1. Depan -> belakang  2. Belakang -> depan  3. Cari permintaan");
    int m = bacaInt("Pilih");
    if (m == 1) tampilDepanKeBelakang(courier);
    else if (m == 2) tampilBelakangKeDepan(courier);
    else if (m == 3) cariCourier(courier, bacaString("Nama item / hero tujuan"));
    else gagal("Pilihan tidak valid.");
}

void tampilMenu() {
    clearScreen();
    judul("DOTA 2 - ITEM SHOP, COURIER & INVENTORY");
    subJudul("Katalog Shop");
    cout << "  1. Lihat Katalog Shop\n  2. Cari Item di Katalog\n";
    subJudul("Courier Delivery");
    cout << "  3. Beli Item\n  4. Lihat Antrian Courier\n  5. Proses Pengiriman\n  6. Batalkan Pengiriman\n";
    subJudul("Inventory Hero");
    cout << "  7. Lihat Inventory\n  8. Cari Item di Inventory\n  9. Jual Item\n 10. Keluar\n\n";
}

int main() {
    initUI();
    addressTree katalog = nullptr;
    ListCourier courier;
    ListHero heroes = nullptr;
    isiDataAwalKatalog(katalog);
    createListCourier(courier);
    isiDataHero(heroes);

    int pilihan = 0;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilih menu");
        if (!cin) break;
        clearScreen();
        switch (pilihan) {
            case 1: menuKatalog(katalog); break;
            case 2: {
                addressTree p = cariItemKatalog(katalog, bacaString("ID atau nama item"));
                if (p == nullptr) gagal("Item tidak ditemukan.");
                else kartuItem(p->item);
                break;
            }
            case 3: beliItem(katalog, courier, heroes); break;
            case 4: menuAntrian(courier); break;
            case 5: kirimItem(courier, heroes); break;
            case 6: batalkanPengiriman(courier, heroes); break;
            case 7: {
                NodeHero *h = pilihHero(heroes);
                if (h != nullptr) tampilInventory(h->info);
                break;
            }
            case 8: {
                NodeHero *h = pilihHero(heroes);
                if (h == nullptr) break;
                NodeInventory *p = searchInventory(h->info, bacaString("ID atau nama item"));
                if (p == nullptr) gagal("Item tidak ada di inventory " + h->info.namaHero + ".");
                else kartuItem(p->info);
                break;
            }
            case 9: jualItem(heroes); break;
            case 10: info("Terima kasih, program selesai."); break;
            default: gagal("Pilihan tidak valid.");
        }
        if (pilihan != 10) tahanLayar();
    } while (pilihan != 10);
    return 0;
}
