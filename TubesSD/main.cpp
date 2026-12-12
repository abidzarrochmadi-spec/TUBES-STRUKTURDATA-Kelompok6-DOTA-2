#include <iostream>
#include <string>
#include <cstdlib>
#include "types.h"
#include "ui.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"
using namespace std;

// ===== Fungsi bantu input =====
string bacaString(string prompt) {
    string s;
    cout << C_CYAN << " " << prompt << C_RESET;
    if (!getline(cin, s)) exit(0);   // input habis / Ctrl+Z
    return s;
}

int bacaInt(string prompt) {
    while (true) {
        string s = bacaString(prompt);
        if (isNumber(s)) return stoi(s);
        peringatan("Input harus berupa angka bulat positif.");
    }
}

bool konfirmasi(string pertanyaan) {
    string s = toLower(bacaString(pertanyaan + " (y/n) > "));
    return s == "y" || s == "ya";
}

NodeHero *pilihHero(ListHero heroes) {
    subJudul("Pilih Hero");
    tampilDaftarHero(heroes);
    cout << endl;
    string in = bacaString("Nomor atau nama hero > ");
    NodeHero *h = isNumber(in) ? getNthHero(heroes, stoi(in)) : cariHero(heroes, in);
    if (h == nullptr) gagal("Hero tidak ditemukan.");
    return h;
}

void tampilStatus(ListHero heroes, ListCourier courier) {
    cout << endl << C_BOLD << "  STATUS" << C_RESET << endl;
    for (NodeHero *p = heroes; p != nullptr; p = p->next) {
        cout << "   " << padKanan(p->info.namaHero, 8)
             << "Gold " << C_YELLOW << padKanan(angkaKeString(p->info.gold), 6) << C_RESET
             << "Slot " << barSlot(p->info.jumlahItem, MAX_SLOT) << " "
             << p->info.jumlahItem << "/" << MAX_SLOT << endl;
    }
    cout << "   Antrian courier: " << C_BOLD << hitungCourier(courier) << C_RESET
         << " permintaan" << endl;
}

void barisMenu(int no, string teks) {
    cout << "   " << C_GREEN << padKanan(angkaKeString(no) + ".", 4) << C_RESET << teks << endl;
}

void tampilMenu(ListHero heroes, ListCourier courier) {
    clearScreen();
    judul("DOTA 2 - ITEM SHOP, COURIER & INVENTORY");
    tampilStatus(heroes, courier);

    cout << endl << C_BOLD << C_YELLOW << "  [ KATALOG SHOP ]" << C_RESET << endl;
    barisMenu(1, "Lihat Katalog Shop (pilih metode traversal)");
    barisMenu(2, "Cari Item di Katalog");
    cout << C_BOLD << C_YELLOW << "  [ COURIER DELIVERY ]" << C_RESET << endl;
    barisMenu(3, "Beli Item (masuk antrian courier)");
    barisMenu(4, "Lihat Antrian Courier");
    barisMenu(5, "Proses Pengiriman Courier");
    barisMenu(6, "Batalkan Pengiriman");
    cout << C_BOLD << C_YELLOW << "  [ INVENTORY HERO ]" << C_RESET << endl;
    barisMenu(7, "Lihat Inventory Hero");
    barisMenu(8, "Cari Item di Inventory");
    barisMenu(9, "Jual Item");
    cout << endl << "   " << C_RED << padKanan("10.", 4) << C_RESET << "Keluar" << endl << endl;
}

// ===== Sub program tambahan =====
// beliItem: cari item di Tree, validasi gold, buat permintaan ke antrian courier (DLL)
void beliItem(addressTree root, ListCourier &courier, ListHero heroes) {
    clearScreen();
    judul("BELI ITEM");
    subJudul("Katalog Shop");
    preOrder(root, 0);

    subJudul("Pilih Item");
    string key = bacaString("ID atau nama item > ");
    addressTree p = cariItemKatalog(root, key);
    if (p == nullptr) { gagal("Item tidak ditemukan di katalog."); return; }

    Item it = p->item;
    cout << endl;
    kartuItem(it);

    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;

    if (h->info.gold < it.harga) {
        cout << endl;
        kotakPesan(C_RED, "GOLD TIDAK CUKUP!",
                   "Gold " + h->info.namaHero + ": " + angkaKeString(h->info.gold) +
                   " | Harga: " + angkaKeString(it.harga));
        return;
    }

    subJudul("Pengiriman");
    int waktu = 0;
    while (waktu <= 0) {
        waktu = bacaInt("Estimasi waktu antar courier (detik) > ");
        if (waktu <= 0) peringatan("Estimasi harus lebih dari 0.");
    }

    cout << endl;
    if (!konfirmasi("Beli " + it.namaItem + " untuk " + h->info.namaHero +
                    " seharga " + angkaKeString(it.harga) + " gold?")) {
        info("Pembelian dibatalkan.");
        return;
    }

    h->info.gold -= it.harga;
    Permintaan req;
    req.item = it;
    req.namaHero = h->info.namaHero;
    req.estimasiWaktu = waktu;
    insertSorted(courier, req);

    cout << endl;
    sukses("Pembelian berhasil, item masuk antrian courier.");
    info("Sisa gold " + h->info.namaHero + ": " + angkaKeString(h->info.gold));
}

// kirimItem: proses permintaan terdepan, cek slot, masukkan ke inventory (SLL)
void kirimItem(ListCourier &courier, ListHero heroes) {
    clearScreen();
    judul("PROSES PENGIRIMAN COURIER");
    if (isEmptyCourier(courier)) { peringatan("Antrian courier kosong."); return; }

    Permintaan depan = courier.first->info;
    NodeHero *h = cariHero(heroes, depan.namaHero);
    if (h == nullptr) { gagal("Hero tujuan tidak ditemukan."); return; }

    subJudul("Permintaan Terdepan");
    info(depan.item.namaItem + " -> " + depan.namaHero + " (" +
         angkaKeString(depan.estimasiWaktu) + " detik)");
    cout << endl;

    if (!cekSlotTersedia(h->info)) {
        kotakPesan(C_RED, "INVENTORY PENUH! Pengiriman ditolak.",
                   "Inventory " + h->info.namaHero + " sudah " + angkaKeString(MAX_SLOT) + "/" +
                   angkaKeString(MAX_SLOT) + " slot.");
        info("Permintaan tetap di antrian. Jual item atau batalkan.");
        return;
    }

    animasiCourier("Courier berangkat mengantar " + depan.item.namaItem + "...");

    Permintaan diproses;
    deleteFirstCourier(courier, diproses);
    insertItemInventory(h->info, diproses.item);

    cout << endl;
    sukses("Courier tiba. " + diproses.item.namaItem + " masuk inventory " + h->info.namaHero + ".");
    subJudul("Inventory Sekarang");
    tampilInventory(h->info);
}

// batalkan pengiriman: hapus node tertentu, gold dikembalikan penuh
void batalkanPengiriman(ListCourier &courier, ListHero heroes) {
    clearScreen();
    judul("BATALKAN PENGIRIMAN");
    if (isEmptyCourier(courier)) { peringatan("Antrian courier kosong."); return; }

    subJudul("Antrian Courier");
    tampilDepanKeBelakang(courier);
    cout << endl;
    int no = bacaInt("Nomor yang dibatalkan (0 = kembali) > ");
    if (no == 0) return;

    NodeCourier *p = getNthCourier(courier, no);
    if (p == nullptr) { gagal("Nomor tidak valid."); return; }

    if (!konfirmasi("Batalkan " + p->info.item.namaItem + " untuk " + p->info.namaHero + "?")) {
        info("Dibatalkan, antrian tidak berubah.");
        return;
    }

    NodeHero *h = cariHero(heroes, p->info.namaHero);
    int refund = p->info.item.harga;
    string nama = p->info.item.namaItem;
    string hero = p->info.namaHero;
    if (h != nullptr) h->info.gold += refund;
    deleteCourierNode(courier, p);

    cout << endl;
    sukses("Pengiriman " + nama + " ke " + hero + " dibatalkan.");
    info("Gold dikembalikan: " + angkaKeString(refund));
}

// jualItem: cari item di inventory, hapus, perbarui gold (50% harga)
void jualItem(ListHero heroes) {
    clearScreen();
    judul("JUAL ITEM");
    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;

    subJudul("Inventory " + h->info.namaHero);
    tampilInventory(h->info);
    if (h->info.first == nullptr) { cout << endl; peringatan("Inventory kosong, tidak ada yang bisa dijual."); return; }

    cout << endl;
    string key = bacaString("ID atau nama item yang dijual > ");
    NodeInventory *p = searchInventory(h->info, key);
    if (p == nullptr) { gagal("Item tidak ada di inventory."); return; }

    int uang = p->info.harga / 2;
    cout << endl;
    kartuItem(p->info);
    if (!konfirmasi("Jual " + p->info.namaItem + " seharga " + angkaKeString(uang) + " gold?")) {
        info("Penjualan dibatalkan.");
        return;
    }

    Item terjual;
    hapusItemInventory(h->info, p, terjual);
    h->info.gold += uang;

    cout << endl;
    sukses(terjual.namaItem + " terjual, +" + angkaKeString(uang) + " gold.");
    subJudul("Inventory Sekarang");
    tampilInventory(h->info);
}

// ===== Menu lain =====
void menuKatalog(addressTree root) {
    clearScreen();
    judul("KATALOG SHOP");
    subJudul("Metode Tampilan");
    barisMenu(1, "Pre-order  (Root - Left - Right)");
    barisMenu(2, "In-order   (Left - Root - Right)");
    barisMenu(3, "Post-order (Left - Right - Root)");
    barisMenu(4, "Per kategori");
    cout << endl;
    int m = bacaInt("Pilih > ");

    clearScreen();
    judul("KATALOG SHOP");
    switch (m) {
        case 1: subJudul("Pre-order");  preOrder(root, 0);  break;
        case 2: subJudul("In-order");   inOrder(root, 0);   break;
        case 3: subJudul("Post-order"); postOrder(root, 0); break;
        case 4: {
            subJudul("Per Kategori");
            tampilDaftarKategori(root);
            cout << endl;
            string k = bacaString("Nama kategori > ");
            cout << endl;
            if (!tampilPerKategori(root, k)) gagal("Kategori tidak ditemukan.");
            break;
        }
        default: gagal("Pilihan tidak valid.");
    }
}

void cariKatalog(addressTree root) {
    clearScreen();
    judul("CARI ITEM DI KATALOG");
    subJudul("Pencarian");
    string key = bacaString("Masukkan ID atau nama item > ");
    addressTree p = cariItemKatalog(root, key);
    cout << endl;
    if (p == nullptr) gagal("Item tidak ditemukan.");
    else { sukses("Item ditemukan:"); kartuItem(p->item); }
}

void menuAntrian(ListCourier courier) {
    clearScreen();
    judul("ANTRIAN COURIER");
    subJudul("Pilih Tampilan");
    barisMenu(1, "Depan -> belakang");
    barisMenu(2, "Belakang -> depan");
    barisMenu(3, "Cari permintaan");
    cout << endl;
    int m = bacaInt("Pilih > ");

    clearScreen();
    judul("ANTRIAN COURIER");
    subJudul("Daftar Pengiriman");
    switch (m) {
        case 1: tampilDepanKeBelakang(courier); break;
        case 2: tampilBelakangKeDepan(courier); break;
        case 3: {
            string k = bacaString("Nama item / hero tujuan > ");
            cout << endl;
            cariCourier(courier, k);
            break;
        }
        default: gagal("Pilihan tidak valid.");
    }
}

void lihatInventory(ListHero heroes) {
    clearScreen();
    judul("INVENTORY HERO");
    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;
    subJudul("Inventory " + h->info.namaHero);
    tampilInventory(h->info);
}

void cariInventory(ListHero heroes) {
    clearScreen();
    judul("CARI ITEM DI INVENTORY");
    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;
    subJudul("Pencarian");
    string key = bacaString("ID atau nama item > ");
    NodeInventory *p = searchInventory(h->info, key);
    cout << endl;
    if (p == nullptr) gagal("Item tidak ada di inventory " + h->info.namaHero + ".");
    else { sukses("Item ditemukan di inventory " + h->info.namaHero + ":"); kartuItem(p->info); }
}

int main() {
    initUI();

    addressTree katalog = nullptr;
    ListCourier courier;
    ListHero heroes = nullptr;

    isiDataAwalKatalog(katalog);
    createListCourier(courier);
    tambahHero(heroes, "Axe", 1500);
    tambahHero(heroes, "Lina", 1000);

    int pilihan = 0;
    do {
        tampilMenu(heroes, courier);
        pilihan = bacaInt("Pilih menu > ");

        switch (pilihan) {
            case 1: menuKatalog(katalog); break;
            case 2: cariKatalog(katalog); break;
            case 3: beliItem(katalog, courier, heroes); break;
            case 4: menuAntrian(courier); break;
            case 5: kirimItem(courier, heroes); break;
            case 6: batalkanPengiriman(courier, heroes); break;
            case 7: lihatInventory(heroes); break;
            case 8: cariInventory(heroes); break;
            case 9: jualItem(heroes); break;
            case 10:
                clearScreen();
                judul("TERIMA KASIH - PROGRAM SELESAI");
                cout << endl;
                break;
            default: gagal("Pilihan tidak valid.");
        }
        if (pilihan != 10) tahanLayar();
    } while (pilihan != 10);

    return 0;
}
