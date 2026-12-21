#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <cctype>
#include <sstream>
using namespace std;

// ===== Tipe data bentukan =====
struct Item {
    int idItem;
    string namaItem;
    string kategori;
    int harga;
    string efek;
};

struct Permintaan {
    Item item;
    string namaHero;
    int estimasiWaktu;   // detik
};

// ===== Fungsi bantu =====
inline string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

inline bool isNumber(const string &s) {
    if (s.empty() || s.size() > 9) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

inline string angkaKeString(int n) {
    ostringstream os;
    os << n;
    return os.str();
}

// true jika "teks" mengandung "kata" (tanpa peduli huruf besar/kecil)
inline bool mengandung(const string &teks, const string &kata) {
    return toLower(teks).find(toLower(kata)) != string::npos;
}

#endif
