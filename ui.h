#ifndef UI_H
#define UI_H

#include <string>
#include "types.h"
using namespace std;

// Kode warna ANSI
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
#define C_RED     "\033[31m"
#define C_GREEN   "\033[32m"
#define C_YELLOW  "\033[33m"
#define C_CYAN    "\033[36m"
#define C_GRAY    "\033[90m"

void initUI();                              // aktifkan warna di Windows
<<<<<<< HEAD
extern bool jedaAktif;                      // false = animasi tanpa jeda (versi web)
=======
>>>>>>> d425d57c37791845fa6cb1c463a41a112a1ddbfa
void jeda(int ms);
void clearScreen();
void garis(int n = 58, char c = '-');
void judul(string teks);                    // banner di bagian atas layar
void subJudul(string teks);                 // judul bagian
void sukses(string teks);                   // [OK]
void gagal(string teks);                    // [X]
void peringatan(string teks);               // [!]
void info(string teks);                     // [i]
void kotakPesan(string warna, string baris1, string baris2 = "");
void kartuItem(const Item &it);             // detail item dalam kotak
void tahanLayar();                          // "Tekan Enter untuk kembali"
void animasiCourier(string teks);           // progress bar pengiriman
string padKanan(string s, int lebar);       // rata kiri, dipotong jika kepanjangan
string barSlot(int terisi, int maks);       // [###...] berwarna

#endif
