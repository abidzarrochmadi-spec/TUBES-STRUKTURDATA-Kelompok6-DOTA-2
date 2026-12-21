#include "ui.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
using namespace std;

void initUI() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004); // virtual terminal
#endif
}

<<<<<<< HEAD
bool jedaAktif = true;

void jeda(int ms) {
    if (!jedaAktif) return;
=======
void jeda(int ms) {
#ifdef __EMSCRIPTEN__
    return; // web: tanpa jeda
#endif
>>>>>>> d425d57c37791845fa6cb1c463a41a112a1ddbfa
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

void clearScreen() {
    cout << "\033[2J\033[H" << flush;
}

void garis(int n, char c) {
    cout << C_GRAY << " " << string(n, c) << C_RESET << endl;
}

string padKanan(string s, int lebar) {
    if ((int)s.size() > lebar) {
        if (lebar <= 1) return s.substr(0, lebar);
        return s.substr(0, lebar - 1) + ".";
    }
    return s + string(lebar - (int)s.size(), ' ');
}

void judul(string teks) {
    const int W = 58;
    int kiri = (W - (int)teks.size()) / 2;
    if (kiri < 0) kiri = 0;
    int kanan = W - kiri - (int)teks.size();
    if (kanan < 0) kanan = 0;
    cout << C_BOLD << C_CYAN;
    cout << " +" << string(W, '=') << "+" << endl;
    cout << " |" << string(kiri, ' ') << teks << string(kanan, ' ') << "|" << endl;
    cout << " +" << string(W, '=') << "+" << C_RESET << endl;
}

void subJudul(string teks) {
    cout << endl << C_BOLD << C_YELLOW << " >> " << teks << C_RESET << endl;
    garis(56, '-');
}

void sukses(string teks)     { cout << C_GREEN  << " [OK] " << C_RESET << teks << endl; }
void gagal(string teks)      { cout << C_RED    << " [X]  " << C_RESET << teks << endl; }
void peringatan(string teks) { cout << C_YELLOW << " [!]  " << C_RESET << teks << endl; }
void info(string teks)       { cout << C_CYAN   << " [i]  " << C_RESET << teks << endl; }

void kotakPesan(string warna, string baris1, string baris2) {
    const int W = 56;
    cout << warna << C_BOLD;
    cout << " +" << string(W, '-') << "+" << endl;
    cout << " | " << padKanan(baris1, W - 2) << " |" << endl;
    if (!baris2.empty())
        cout << " | " << padKanan(baris2, W - 2) << " |" << endl;
    cout << " +" << string(W, '-') << "+" << C_RESET << endl;
}

void kartuItem(const Item &it) {
    const int W = 52;
    string pagar = " +" + string(W, '-') + "+";
    cout << C_CYAN << pagar << endl;
    cout << " | " << C_BOLD
         << padKanan("[" + angkaKeString(it.idItem) + "] " + it.namaItem, W - 2)
         << C_RESET << C_CYAN << " |" << endl;
    cout << " | " << padKanan("Kategori : " + it.kategori, W - 2) << " |" << endl;
    cout << " | " << padKanan("Harga    : " + angkaKeString(it.harga) + " gold", W - 2) << " |" << endl;
    cout << " | " << padKanan("Efek     : " + it.efek, W - 2) << " |" << endl;
    cout << pagar << C_RESET << endl;
}

void tahanLayar() {
    cout << endl << C_GRAY << " Tekan Enter untuk kembali ke menu..." << C_RESET;
    string s;
    getline(cin, s);
}

void animasiCourier(string teks) {
    cout << C_CYAN << " " << teks << C_RESET << endl;
    const int N = 24;
    for (int i = 0; i <= N; i++) {
        cout << "\r " << C_GREEN << "[";
        for (int j = 0; j < N; j++) cout << (j < i ? '=' : (j == i ? '>' : ' '));
        cout << "] " << (i * 100 / N) << "%" << C_RESET << flush;
        jeda(45);
    }
    cout << endl;
}

string barSlot(int terisi, int maks) {
    string warna = C_GREEN;
    if (terisi >= maks) warna = C_RED;
    else if (terisi >= maks - 2) warna = C_YELLOW;
    string bar = "[";
    for (int i = 0; i < maks; i++) bar += (i < terisi ? '#' : '.');
    bar += "]";
    return warna + bar + C_RESET;
}
