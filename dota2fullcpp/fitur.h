#ifndef FITUR_H
#define FITUR_H

#include "types.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"

// Fitur utama, dipakai bersama oleh versi konsol (main.cpp) dan versi web (web.cpp)
void isiDataHero(ListHero &L);
string bacaString(string prompt);
int bacaInt(string prompt);
NodeHero *pilihHero(ListHero heroes);       // dengan nomor atau nama

void beliItem(addressTree root, ListCourier &courier, ListHero heroes);
// dariBelakang = true: kirim dari ujung belakang antrian (saat urutan dibalik)
void kirimItem(ListCourier &courier, ListHero heroes, bool dariBelakang = false);
void batalkanPengiriman(ListCourier &courier, ListHero heroes);
void jualItem(ListHero heroes);

#endif
