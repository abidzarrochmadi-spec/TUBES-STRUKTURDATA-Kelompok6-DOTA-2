#include <iostream>
#include "types.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"
#include "ui.h"
<<<<<<< HEAD
#include "fitur.h"
using namespace std;

=======
using namespace std;

// ===== Daftar hero (ubah di sini) =====
void isiDataHero(ListHero &L) {
    tambahHero(L, "Axe", 1500);
    tambahHero(L, "Lina", 1000);
    tambahHero(L, "Pudge", 1500);
    tambahHero(L, "Juggernaut", 2000);
    tambahHero(L, "Crystal Maiden", 1000);
    tambahHero(L, "Sniper", 1500);
    tambahHero(L, "Invoker", 2500);
    tambahHero(L, "Phantom Assassin", 3000);
    tambahHero(L, "Drow Ranger", 2000);
    tambahHero(L, "Earthshaker", 5000);
}

// ===== Fungsi bantu input =====
string bacaString(string prompt) {
    string s;
    cout << " " << prompt << " > ";
    getline(cin, s);
    return s;
}

int bacaInt(string prompt) {
    while (true) {
        string s = bacaString(prompt);
        if (isNumber(s)) return stoi(s);
        if (!cin) return 0;
        gagal("Input harus berupa angka bulat.");
    }
}

// pilih hero dengan nomor atau nama
NodeHero *pilihHero(ListHero heroes) {
    subJudul("Pilih Hero");
    tampilDaftarHero(heroes);
    string s = bacaString("Nomor atau nama hero");
    NodeHero *h = nullptr;
    if (!isNumber(s)) h = cariHero(heroes, s);
    else if (stoi(s) > 0) h = getNthHero(heroes, stoi(s));
    if (h == nullptr) gagal("Hero tidak ditemukan.");
    return h;
}

// ===== Fitur utama =====
void beliItem(addressTree root, ListCourier &courier, ListHero heroes) {
    addressTree p = cariItemKatalog(root, bacaString("ID atau nama item"));
    if (p == nullptr) { gagal("Item tidak ditemukan di katalog."); return; }
    Item it = p->item;
    kartuItem(it);

    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;
    if (h->info.gold < it.harga) {
        gagal("Gold tidak cukup! Gold " + h->info.namaHero + ": " + angkaKeString(h->info.gold)
              + ", harga: " + angkaKeString(it.harga));
        return;
    }

    int waktu = bacaInt("Estimasi waktu antar courier (detik)");
    if (waktu <= 0) { gagal("Estimasi harus lebih dari 0."); return; }

    h->info.gold -= it.harga;
    Permintaan req;
    req.item = it;
    req.namaHero = h->info.namaHero;
    req.estimasiWaktu = waktu;
    insertSorted(courier, req);
    sukses(it.namaItem + " masuk antrian. Sisa gold " + h->info.namaHero + ": " + angkaKeString(h->info.gold));
}

void kirimItem(ListCourier &courier, ListHero heroes) {
    if (isEmptyCourier(courier)) { peringatan("Antrian courier kosong."); return; }
    Permintaan depan = courier.first->info;
    NodeHero *h = cariHero(heroes, depan.namaHero);
    if (h == nullptr) { gagal("Hero tujuan tidak ditemukan."); return; }
    if (!cekSlotTersedia(h->info)) {
        peringatan("Inventory " + h->info.namaHero + " penuh. Jual item atau batalkan pengiriman.");
        return;
    }
    Permintaan diproses;
    deleteFirstCourier(courier, diproses);
    animasiCourier("Courier berangkat mengantar " + diproses.item.namaItem);
    insertItemInventory(h->info, diproses.item);
    sukses(diproses.item.namaItem + " sampai di " + h->info.namaHero + ". Slot "
           + angkaKeString(h->info.jumlahItem) + "/" + angkaKeString(MAX_SLOT));
}

void batalkanPengiriman(ListCourier &courier, ListHero heroes) {
    if (isEmptyCourier(courier)) { peringatan("Antrian courier kosong."); return; }
    tampilDepanKeBelakang(courier);
    int no = bacaInt("Nomor yang dibatalkan (0 = kembali)");
    if (no == 0) return;
    NodeCourier *p = getNthCourier(courier, no);
    if (p == nullptr) { gagal("Nomor tidak valid."); return; }
    NodeHero *h = cariHero(heroes, p->info.namaHero);
    if (h != nullptr) h->info.gold += p->info.item.harga;
    sukses(p->info.item.namaItem + " dibatalkan. Gold dikembalikan: " + angkaKeString(p->info.item.harga));
    deleteCourierNode(courier, p);
}

void jualItem(ListHero heroes) {
    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;
    tampilInventory(h->info);
    if (h->info.first == nullptr) return;
    NodeInventory *p = searchInventory(h->info, bacaString("ID atau nama item yang dijual"));
    if (p == nullptr) { gagal("Item tidak ada di inventory."); return; }
    Item terjual;
    hapusItemInventory(h->info, p, terjual);
    h->info.gold += terjual.harga / 2;
    sukses(terjual.namaItem + " dijual " + angkaKeString(terjual.harga / 2) + " gold. Gold "
           + h->info.namaHero + ": " + angkaKeString(h->info.gold));
}

>>>>>>> d425d57c37791845fa6cb1c463a41a112a1ddbfa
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
