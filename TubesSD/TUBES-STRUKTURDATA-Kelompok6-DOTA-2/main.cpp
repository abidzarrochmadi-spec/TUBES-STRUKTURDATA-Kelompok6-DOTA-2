#include <iostream>
#include <string>
#include "types.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"
using namespace std;

// ===== Fungsi bantu input =====
string bacaString(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int bacaInt(string prompt) {
    while (true) {
        string s = bacaString(prompt);
        if (isNumber(s)) return stoi(s);
        cout << "Input harus berupa angka bulat positif." << endl;
    }
}

NodeHero *pilihHero(ListHero heroes) {
    tampilDaftarHero(heroes);
    string nama = bacaString("Nama hero: ");
    NodeHero *h = cariHero(heroes, nama);
    if (h == nullptr) cout << "Hero tidak ditemukan." << endl;
    return h;
}

// ===== Sub program tambahan =====
// beliItem: cari item di Tree, validasi gold, buat permintaan ke antrian courier (DLL)
void beliItem(addressTree root, ListCourier &courier, ListHero heroes) {
    string key = bacaString("Masukkan ID atau nama item: ");
    addressTree p = cariItemKatalog(root, key);
    if (p == nullptr) { cout << "Item tidak ditemukan di katalog." << endl; return; }

    Item it = p->item;
    cout << "Item: [" << it.idItem << "] " << it.namaItem << " (" << it.harga << " gold) - " << it.efek << endl;

    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;

    if (h->info.gold < it.harga) {
        cout << "Gold tidak cukup! Gold " << h->info.namaHero << ": " << h->info.gold
             << ", harga: " << it.harga << endl;
        return;
    }

    int waktu = 0;
    while (waktu <= 0) waktu = bacaInt("Estimasi waktu antar courier (detik, > 0): ");

    h->info.gold -= it.harga;
    Permintaan req;
    req.item = it;
    req.namaHero = h->info.namaHero;
    req.estimasiWaktu = waktu;
    insertSorted(courier, req);

    cout << "Pembelian berhasil, masuk antrian courier. Sisa gold " << h->info.namaHero
         << ": " << h->info.gold << endl;
}

// kirimItem: proses permintaan terdepan, cek slot, masukkan ke inventory (SLL)
void kirimItem(ListCourier &courier, ListHero heroes) {
    if (isEmptyCourier(courier)) { cout << "Antrian courier kosong." << endl; return; }

    Permintaan depan = courier.first->info;
    NodeHero *h = cariHero(heroes, depan.namaHero);
    if (h == nullptr) { cout << "Hero tujuan tidak ditemukan." << endl; return; }

    if (!cekSlotTersedia(h->info)) {
        cout << "PERINGATAN: Inventory " << h->info.namaHero << " penuh (" << MAX_SLOT
             << "/" << MAX_SLOT << " slot)! Pengiriman " << depan.item.namaItem
             << " ditolak." << endl;
        cout << "Permintaan tetap di antrian. Jual item dulu atau batalkan pengiriman." << endl;
        return;
    }

    Permintaan diproses;
    deleteFirstCourier(courier, diproses);
    insertItemInventory(h->info, diproses.item);
    cout << "Courier mengantar " << diproses.item.namaItem << " ke " << h->info.namaHero << "." << endl;
    cout << "Slot terpakai: " << h->info.jumlahItem << "/" << MAX_SLOT << endl;
}

// batalkan pengiriman: hapus node tertentu, gold dikembalikan penuh
void batalkanPengiriman(ListCourier &courier, ListHero heroes) {
    if (isEmptyCourier(courier)) { cout << "Antrian courier kosong." << endl; return; }
    tampilDepanKeBelakang(courier);
    int no = bacaInt("Nomor permintaan yang dibatalkan (0 = kembali): ");
    if (no == 0) return;

    NodeCourier *p = getNthCourier(courier, no);
    if (p == nullptr) { cout << "Nomor tidak valid." << endl; return; }

    NodeHero *h = cariHero(heroes, p->info.namaHero);
    if (h != nullptr) h->info.gold += p->info.item.harga;
    cout << "Pengiriman " << p->info.item.namaItem << " ke " << p->info.namaHero
         << " dibatalkan, gold dikembalikan " << p->info.item.harga << "." << endl;
    deleteCourierNode(courier, p);
}

// jualItem: cari item di inventory, hapus, perbarui gold (50% harga)
void jualItem(ListHero heroes) {
    NodeHero *h = pilihHero(heroes);
    if (h == nullptr) return;

    tampilInventory(h->info);
    if (h->info.first == nullptr) return;

    string key = bacaString("ID atau nama item yang dijual: ");
    NodeInventory *p = searchInventory(h->info, key);
    if (p == nullptr) { cout << "Item tidak ada di inventory." << endl; return; }

    Item terjual;
    hapusItemInventory(h->info, p, terjual);
    int uang = terjual.harga / 2;
    h->info.gold += uang;
    cout << terjual.namaItem << " dijual seharga " << uang << " gold. Gold " << h->info.namaHero
         << " sekarang: " << h->info.gold << ", slot: " << h->info.jumlahItem << "/" << MAX_SLOT << endl;
}

// ===== Menu =====
void menuKatalog(addressTree root) {
    cout << "1. Pre-order  2. In-order  3. Post-order  4. Per kategori" << endl;
    int m = bacaInt("Pilih: ");
    cout << endl;
    switch (m) {
        case 1: preOrder(root, 0); break;
        case 2: inOrder(root, 0); break;
        case 3: postOrder(root, 0); break;
        case 4: {
            tampilDaftarKategori(root);
            string k = bacaString("Nama kategori: ");
            if (!tampilPerKategori(root, k)) cout << "Kategori tidak ditemukan." << endl;
            break;
        }
        default: cout << "Pilihan tidak valid." << endl;
    }
}

void menuAntrian(ListCourier courier) {
    cout << "1. Depan -> belakang  2. Belakang -> depan  3. Cari permintaan" << endl;
    int m = bacaInt("Pilih: ");
    switch (m) {
        case 1: tampilDepanKeBelakang(courier); break;
        case 2: tampilBelakangKeDepan(courier); break;
        case 3: cariCourier(courier, bacaString("Nama item / hero tujuan: ")); break;
        default: cout << "Pilihan tidak valid." << endl;
    }
}

int main() {
    addressTree katalog = nullptr;
    ListCourier courier;
    ListHero heroes = nullptr;

    isiDataAwalKatalog(katalog);
    createListCourier(courier);
    tambahHero(heroes, "Axe", 1500);
    tambahHero(heroes, "Lina", 1000);

    int pilihan = 0;
    do {
        cout << "\n=== DOTA 2 Item Shop, Courier & Inventory ===" << endl;
        cout << "1. Lihat Katalog Shop (pilih metode traversal)" << endl;
        cout << "2. Cari Item di Katalog" << endl;
        cout << "3. Beli Item (masuk antrian courier)" << endl;
        cout << "4. Lihat Antrian Courier" << endl;
        cout << "5. Proses Pengiriman Courier" << endl;
        cout << "6. Batalkan Pengiriman" << endl;
        cout << "7. Lihat Inventory Hero" << endl;
        cout << "8. Cari Item di Inventory" << endl;
        cout << "9. Jual Item" << endl;
        cout << "10. Keluar" << endl;
        pilihan = bacaInt("Pilih menu: ");
        cout << endl;

        switch (pilihan) {
            case 1: menuKatalog(katalog); break;
            case 2: {
                string key = bacaString("Masukkan ID atau nama item: ");
                addressTree p = cariItemKatalog(katalog, key);
                if (p == nullptr) cout << "Item tidak ditemukan." << endl;
                else cout << "Ditemukan: [" << p->item.idItem << "] " << p->item.namaItem
                          << " | " << p->item.kategori << " | " << p->item.harga
                          << " gold | " << p->item.efek << endl;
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
                string key = bacaString("ID atau nama item: ");
                NodeInventory *p = searchInventory(h->info, key);
                if (p == nullptr) cout << "Item tidak ada di inventory " << h->info.namaHero << "." << endl;
                else cout << "Ditemukan: [" << p->info.idItem << "] " << p->info.namaItem
                          << " | " << p->info.kategori << " | " << p->info.harga << " gold" << endl;
                break;
            }
            case 9: jualItem(heroes); break;
            case 10: cout << "Terima kasih, program selesai." << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 10);

    return 0;
}
