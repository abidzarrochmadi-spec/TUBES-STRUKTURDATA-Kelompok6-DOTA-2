#include <iostream>
#include "fitur.h"
#include "ui.h"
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

void kirimItem(ListCourier &courier, ListHero heroes, bool dariBelakang) {
    if (isEmptyCourier(courier)) { peringatan("Antrian courier kosong."); return; }
    Permintaan berikut = dariBelakang ? courier.last->info : courier.first->info;
    NodeHero *h = cariHero(heroes, berikut.namaHero);
    if (h == nullptr) { gagal("Hero tujuan tidak ditemukan."); return; }
    if (!cekSlotTersedia(h->info)) {
        peringatan("Inventory " + h->info.namaHero + " penuh. Jual item atau batalkan pengiriman.");
        return;
    }
    Permintaan diproses;
    if (dariBelakang) deleteLastCourier(courier, diproses);
    else deleteFirstCourier(courier, diproses);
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
