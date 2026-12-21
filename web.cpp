// =====================================================================
//  Versi WEBSITE - seluruhnya C++, tanpa JavaScript.
//  Program ini menjalankan server HTTP kecil. Setiap halaman disusun
//  langsung dari struktur data (tree katalog, DLL courier, SLL inventory).
//  Jalankan program, lalu buka http://localhost:8080 di browser.
// =====================================================================
#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include "types.h"
#include "tree.h"
#include "courier.h"
#include "inventory.h"
#include "fitur.h"
#include "ui.h"

#ifdef _WIN32
#include <winsock2.h>
typedef SOCKET Soket;
#define tutupSoket closesocket
#define FLAG_KIRIM 0
#else
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int Soket;
#define INVALID_SOCKET (-1)
#define tutupSoket close
#define FLAG_KIRIM MSG_NOSIGNAL
#endif
using namespace std;

// ===== Data program (sama seperti versi konsol) =====
static addressTree katalog = nullptr;
static ListCourier courier;
static ListHero heroes = nullptr;

static string pesan, jenisPesan;      // hasil aksi terakhir: "ok", "x", "warn"
static string waktuTerakhir = "10";   // isian waktu antar terakhir

// ===== Fungsi bantu teks =====
static string hapusWarna(const string &s) {          // buang kode warna ANSI
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '\033' && i + 1 < s.size() && s[i + 1] == '[') {
            i += 2;
            while (i < s.size() && !isalpha((unsigned char)s[i])) i++;
        } else r += s[i];
    }
    return r;
}

static string escHtml(const string &s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '&') r += "&amp;";
        else if (c == '<') r += "&lt;";
        else if (c == '>') r += "&gt;";
        else if (c == '"') r += "&quot;";
        else if (c == '\'') r += "&#39;";
        else r += c;
    }
    return r;
}

static int nilaiHex(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static string urlDecode(const string &s) {
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '+') r += ' ';
        else if (s[i] == '%' && i + 2 < s.size() && nilaiHex(s[i + 1]) >= 0 && nilaiHex(s[i + 2]) >= 0) {
            r += (char)(nilaiHex(s[i + 1]) * 16 + nilaiHex(s[i + 2]));
            i += 2;
        } else r += s[i];
    }
    return r;
}

static string urlEncode(const string &s) {
    const char *hex = "0123456789ABCDEF";
    string r;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = s[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.') r += (char)c;
        else { r += '%'; r += hex[c >> 4]; r += hex[c & 15]; }
    }
    return r;
}

// ambil nilai "kunci" dari "a=1&b=2" (query string / isi form)
static string ambil(const string &data, const string &kunci) {
    size_t i = 0;
    while (i <= data.size()) {
        size_t j = data.find('&', i);
        if (j == string::npos) j = data.size();
        string pasangan = data.substr(i, j - i);
        size_t sama = pasangan.find('=');
        string k = urlDecode(pasangan.substr(0, sama));
        if (k == kunci) return sama == string::npos ? "" : urlDecode(pasangan.substr(sama + 1));
        i = j + 1;
    }
    return "";
}

// ===== Menjalankan fungsi versi konsol =====
// Input form dimasukkan sebagai "ketikan keyboard", output cout ditangkap.
enum Aksi { BELI, KIRIM_DEPAN, KIRIM_BELAKANG, BATAL, JUAL, TRAV_PRE, TRAV_IN, TRAV_POST };

static string jalankan(Aksi a, const string &input) {
    istringstream in(input);
    ostringstream out;
    streambuf *lamaIn = cin.rdbuf(in.rdbuf());
    streambuf *lamaOut = cout.rdbuf(out.rdbuf());
    switch (a) {
        case BELI:           beliItem(katalog, courier, heroes); break;
        case KIRIM_DEPAN:    kirimItem(courier, heroes, false); break;
        case KIRIM_BELAKANG: kirimItem(courier, heroes, true); break;
        case BATAL:          batalkanPengiriman(courier, heroes); break;
        case JUAL:           jualItem(heroes); break;
        case TRAV_PRE:       preOrder(katalog, 0); break;
        case TRAV_IN:        inOrder(katalog, 0); break;
        case TRAV_POST:      postOrder(katalog, 0); break;
    }
    cin.rdbuf(lamaIn);
    cout.rdbuf(lamaOut);
    cin.clear();
    return hapusWarna(out.str());
}

// simpan pesan [OK] / [X] / [!] terakhir dari output untuk ditampilkan
static void simpanPesan(const string &out) {
    const char *tanda[3] = {"[OK]", "[X]", "[!]"};
    const char *jenis[3] = {"ok", "x", "warn"};
    size_t posisi = string::npos;
    int pilih = -1;
    for (int t = 0; t < 3; t++) {
        size_t p = out.rfind(tanda[t]);
        if (p != string::npos && (posisi == string::npos || p > posisi)) { posisi = p; pilih = t; }
    }
    if (pilih < 0) { pesan.clear(); jenisPesan.clear(); return; }
    size_t mulai = posisi + strlen(tanda[pilih]);
    size_t akhir = out.find('\n', mulai);
    string isi = out.substr(mulai, akhir == string::npos ? string::npos : akhir - mulai);
    size_t a = isi.find_first_not_of(' ');
    pesan = (a == string::npos) ? "" : isi.substr(a);
    jenisPesan = jenis[pilih];
    cout << " [web] " << tanda[pilih] << " " << pesan << endl;   // log di jendela konsol
}

// ===== Keadaan halaman (hero terpilih, pencarian, urutan antrian) =====
struct Keadaan {
    string hero, q, urut, trav;
};

static string linkKeadaan(const Keadaan &k, const string &bagian = "") {
    string s = "/?hero=" + urlEncode(k.hero);
    if (!k.q.empty()) s += "&q=" + urlEncode(k.q);
    if (k.urut == "balik") s += "&urut=balik";
    if (!k.trav.empty()) s += "&trav=" + urlEncode(k.trav);
    if (!bagian.empty()) s += "#" + bagian;
    return s;
}

static string hidden(const string &nama, const string &nilai) {
    return "<input type=hidden name=" + nama + " value=\"" + escHtml(nilai) + "\">";
}

static string hiddenKeadaan(const Keadaan &k) {
    return hidden("hero", k.hero) + hidden("q", k.q) + hidden("urut", k.urut) + hidden("trav", k.trav);
}

static bool cocok(const Item &it, const string &q) {
    if (q.empty()) return true;
    if (isNumber(q)) return it.idItem == stoi(q);
    return mengandung(it.namaItem, q);
}

static string kotakSlot(int terisi) {          // 6 kotak kecil penanda slot
    string s = "<span class=pips aria-hidden=true>";
    for (int i = 0; i < MAX_SLOT; i++) s += (i < terisi ? "<i class=on></i>" : "<i></i>");
    return s + "</span>";
}

// ===== Tampilan =====
static const char *CSS = R"CSS(
:root{color-scheme:light;--bg:#eef1f5;--panel:#fff;--soft:#f6f8fb;--ink:#1a2230;--mute:#627086;--line:#dbe1e9;
--accent:#b8322a;--gold:#8a6100;--ok:#1f7a3f;--ok-bg:#e7f4eb;--x:#b3261e;--x-bg:#fbeae8;--warn:#8a5a00;--warn-bg:#fff4dc}
@media (prefers-color-scheme:dark){:root{color-scheme:dark;--bg:#12161d;--panel:#1b212b;--soft:#222a36;--ink:#e6ebf2;
--mute:#94a1b4;--line:#2f3947;--accent:#e0564b;--gold:#f0bd45;--ok:#7ad69a;--ok-bg:#16301f;--x:#ff8a7d;--x-bg:#3a1c1a;--warn:#f0bd45;--warn-bg:#352a12}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);font:14px/1.5 "Segoe UI",system-ui,-apple-system,sans-serif}
.wrap{max-width:1200px;margin:0 auto;padding:0 20px}
.top{background:var(--panel);border-bottom:1px solid var(--line);margin-bottom:20px}
.top .wrap{display:flex;align-items:center;justify-content:space-between;gap:12px;padding-top:16px;padding-bottom:16px}
.top h1{margin:0;font-size:22px}.top h1 span{color:var(--accent)}
.top p{margin:2px 0 0;color:var(--mute)}
.tag{border:1px solid var(--line);border-radius:999px;padding:4px 12px;color:var(--mute);font-size:13px;white-space:nowrap}
.pesan{position:sticky;top:0;z-index:5;padding-top:6px;padding-bottom:10px;background:var(--bg)}
.alert{border:1px solid;border-radius:8px;padding:10px 14px;font-weight:600}
.alert b{margin-right:8px}
.alert.ok{color:var(--ok);background:var(--ok-bg)}.alert.x{color:var(--x);background:var(--x-bg)}.alert.warn{color:var(--warn);background:var(--warn-bg)}
.grid{display:grid;grid-template-columns:minmax(0,1.55fr) minmax(330px,1fr);gap:20px;align-items:start;padding-bottom:30px}
@media (max-width:900px){.grid{grid-template-columns:1fr}}
.card{background:var(--panel);border:1px solid var(--line);border-radius:10px;padding:18px;margin-bottom:20px;scroll-margin-top:70px}
.head{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;margin-bottom:14px}
h2{margin:0;font-size:17px}
h3{margin:18px 0 8px;font-size:12px;text-transform:uppercase;letter-spacing:.08em;color:var(--mute)}
h3 small{font-weight:400;text-transform:none;letter-spacing:0;margin-left:6px}
button,input,.btn{font:inherit;color:inherit;background:var(--panel);border:1px solid var(--line);border-radius:6px;padding:6px 12px;text-decoration:none;display:inline-block}
button,.btn{cursor:pointer}button:hover,.btn:hover{border-color:var(--mute)}
:focus-visible{outline:2px solid var(--accent);outline-offset:2px}
form{margin:0}
.cari{display:flex;gap:6px}.cari input{width:210px}
.primary{background:var(--accent);border-color:var(--accent);color:#fff;font-weight:600}
.primary:hover{filter:brightness(1.08);border-color:var(--accent)}
button:disabled{opacity:.45;cursor:not-allowed;filter:none}
.beli{display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:10px;background:var(--soft);border:1px solid var(--line);border-radius:8px;padding:10px 12px}
.beli input{width:84px;margin:0 6px}
.gold{color:var(--gold);font-weight:600}
.items{display:grid;grid-template-columns:repeat(auto-fill,minmax(170px,1fr));gap:8px}
.item{display:flex;flex-direction:column;text-align:left;padding:10px 12px;gap:2px;min-height:88px}
.item:hover{border-color:var(--gold);background:var(--soft)}
.item .nama{font-weight:600}
.item .efek{font-size:12px;color:var(--mute);flex:1}
.item .meta{display:flex;justify-content:space-between;font-size:12px;margin-top:4px}
.item .id{color:var(--mute)}
.item.mahal{opacity:.55}.item.mahal .harga{color:var(--x)}
.seg{display:inline-flex;border:1px solid var(--line);border-radius:6px;overflow:hidden}
.seg>*{border:0;border-radius:0;border-right:1px solid var(--line);padding:6px 10px;font-size:13px}.seg>*:last-child{border-right:0}
.seg .aktif{background:var(--ink);color:var(--panel)}
pre{background:var(--soft);border:1px solid var(--line);border-radius:8px;padding:12px;margin:0;max-height:360px;overflow:auto;font:12.5px/1.55 Consolas,"Cascadia Mono",monospace}
.kosong{color:var(--mute);margin:0}
.heroes{display:grid;grid-template-columns:1fr 1fr;gap:6px}
.hero{display:flex;justify-content:space-between;align-items:center;text-align:left;padding:7px 10px;gap:6px}
.hero small{display:block;color:var(--mute);font-size:11.5px}
.hero.aktif{border-color:var(--accent);box-shadow:inset 3px 0 0 var(--accent);background:var(--soft)}
.pips{display:inline-flex;gap:3px;vertical-align:middle}
.pips i{width:10px;height:10px;border-radius:2px;background:var(--line)}.pips i.on{background:var(--gold)}
.slots{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.slot{min-height:78px;border-radius:8px;padding:8px;font-size:13px;display:flex;flex-direction:column;justify-content:center;align-items:center;text-align:center;gap:2px}
button.slot{border:2px solid var(--line);font-weight:600}button.slot:hover{border-color:var(--x)}
button.slot small{color:var(--mute);font-size:11.5px;font-weight:400}
div.slot{border:2px dashed var(--line);color:var(--mute);font-size:12px}
.slot.hit{border-color:var(--gold)}
.catatan{color:var(--mute);font-size:12px;margin:10px 0 0}
.list{font:12px Consolas,monospace;color:var(--mute);background:var(--soft);border-radius:6px;padding:6px 8px;margin-top:8px;word-break:break-word}
.bar{display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;margin-bottom:12px}
table{width:100%;border-collapse:collapse;font-size:13px}
th{text-align:left;font-size:11.5px;text-transform:uppercase;letter-spacing:.06em;color:var(--mute);font-weight:600;padding:6px;border-bottom:1px solid var(--line)}
td{padding:8px 6px;border-bottom:1px solid var(--line);vertical-align:middle}
tr.next td{background:var(--ok-bg)}
.badge{display:block;width:fit-content;font-size:11px;font-weight:700;color:var(--ok);border:1px solid currentColor;border-radius:999px;padding:0 7px;margin-top:3px}
td button{padding:3px 9px;font-size:12px}
.kanan{white-space:nowrap;text-align:right}
)CSS";

static void tulisKatalog(ostringstream &o, const Keadaan &k, NodeHero *h) {
    o << "<section class=card id=katalog><div class=head><h2>Katalog Shop</h2>"
         "<form method=get action=\"/\" class=cari>" << hidden("hero", k.hero) << hidden("urut", k.urut)
      << "<input name=q value=\"" << escHtml(k.q) << "\" placeholder=\"Cari ID atau nama item\" aria-label=\"Cari item\">"
         "<button>Cari</button>";
    if (!k.q.empty()) {
        Keadaan tanpaQ = k;
        tanpaQ.q = "";
        o << "<a class=btn href=\"" << escHtml(linkKeadaan(tanpaQ)) << "\">Reset</a>";
    }
    o << "</form></div>";

    o << "<form method=post action=\"/beli\">" << hiddenKeadaan(k)
      << "<div class=beli><span>Membeli untuk <b>" << escHtml(h->info.namaHero) << "</b> &middot; "
         "<span class=gold>" << h->info.gold << " gold</span></span>"
         "<label>Waktu antar<input name=waktu type=number min=1 max=999999999 required value=\""
      << escHtml(waktuTerakhir) << "\">detik</label></div>";

    bool ada = false;
    for (addressTree kat = katalog->child; kat != nullptr; kat = kat->sibling) {
        int jumlah = 0;
        for (addressTree it = kat->child; it != nullptr; it = it->sibling)
            if (cocok(it->item, k.q)) jumlah++;
        if (jumlah == 0) continue;
        ada = true;
        o << "<h3>" << escHtml(kat->kategori) << "<small>" << jumlah << " item</small></h3><div class=items>";
        for (addressTree it = kat->child; it != nullptr; it = it->sibling) {
            if (!cocok(it->item, k.q)) continue;
            bool mahal = it->item.harga > h->info.gold;
            o << "<button name=id value=" << it->item.idItem << " class=\"item" << (mahal ? " mahal" : "") << "\""
              << (mahal ? " title=\"Gold tidak cukup\"" : "") << ">"
              << "<span class=nama>" << escHtml(it->item.namaItem) << "</span>"
              << "<span class=efek>" << escHtml(it->item.efek) << "</span>"
              << "<span class=meta><span class=id>#" << it->item.idItem << "</span>"
              << "<span class=\"harga gold\">" << it->item.harga << " gold</span></span></button>";
        }
        o << "</div>";
    }
    if (!ada) o << "<p class=kosong style=\"margin-top:14px\">Item tidak ditemukan. Coba nama atau ID lain.</p>";
    o << "</form></section>";
}

static void tulisTraversal(ostringstream &o, const Keadaan &k) {
    const char *kode[3] = {"pre", "in", "post"};
    const char *nama[3] = {"Pre-order", "In-order", "Post-order"};
    o << "<section class=card id=traversal><div class=head><h2>Traversal Tree Katalog</h2>"
         "<form method=get action=\"/#traversal\" class=seg>" << hidden("hero", k.hero) << hidden("q", k.q) << hidden("urut", k.urut);
    for (int i = 0; i < 3; i++)
        o << "<button name=trav value=" << kode[i] << (k.trav == kode[i] ? " class=aktif" : "") << ">" << nama[i] << "</button>";
    o << "</form></div>";
    if (k.trav == "pre")       o << "<pre>" << escHtml(jalankan(TRAV_PRE, "")) << "</pre>";
    else if (k.trav == "in")   o << "<pre>" << escHtml(jalankan(TRAV_IN, "")) << "</pre>";
    else if (k.trav == "post") o << "<pre>" << escHtml(jalankan(TRAV_POST, "")) << "</pre>";
    else o << "<p class=kosong>Pilih metode traversal untuk menampilkan isi tree katalog.</p>";
    o << "</section>";
}

static void tulisHero(ostringstream &o, const Keadaan &k, NodeHero *h) {
    o << "<section class=card id=hero><div class=head><h2>Pilih Hero</h2></div>"
         "<form method=get action=\"/\" class=heroes>" << hidden("q", k.q) << hidden("urut", k.urut) << hidden("trav", k.trav);
    for (NodeHero *p = heroes; p != nullptr; p = p->next) {
        o << "<button name=hero value=\"" << escHtml(p->info.namaHero) << "\" class=\"hero" << (p == h ? " aktif" : "") << "\""
          << (p == h ? " aria-pressed=true" : "") << "><span>" << escHtml(p->info.namaHero)
          << "<small>slot " << p->info.jumlahItem << "/" << MAX_SLOT << "</small></span>"
          << "<span class=gold>" << p->info.gold << "</span></button>";
    }
    o << "</form></section>";
}

static void tulisInventory(ostringstream &o, const Keadaan &k, NodeHero *h) {
    o << "<section class=card id=inventory><div class=head><h2>Inventory " << escHtml(h->info.namaHero) << "</h2>"
      << "<span>" << kotakSlot(h->info.jumlahItem) << " " << h->info.jumlahItem << "/" << MAX_SLOT << " slot</span></div>";
    o << "<form method=post action=\"/jual\" class=slots>" << hiddenKeadaan(k);
    NodeInventory *q = h->info.first;
    for (int n = 0; n < MAX_SLOT; n++) {
        if (q != nullptr) {
            bool hit = !k.q.empty() && cocok(q->info, k.q);
            o << "<button name=id value=" << q->info.idItem << " class=\"slot" << (hit ? " hit" : "") << "\""
              << " title=\"Jual " << escHtml(q->info.namaItem) << "\">" << escHtml(q->info.namaItem)
              << "<small>jual " << q->info.harga / 2 << " gold</small></button>";
            q = q->next;
        } else {
            o << "<div class=slot>Slot " << n + 1 << " kosong</div>";
        }
    }
    o << "</form><p class=catatan>Klik item untuk menjual dengan 50% harga.</p><div class=list>";
    for (NodeInventory *r = h->info.first; r != nullptr; r = r->next)
        o << "[" << r->info.idItem << ", " << escHtml(r->info.namaItem) << "] &rarr; ";
    o << "NIL</div></section>";
}

static void tulisAntrian(ostringstream &o, const Keadaan &k) {
    bool balik = (k.urut == "balik");
    Keadaan depan = k, belakang = k;
    depan.urut = "";
    belakang.urut = "balik";
    o << "<section class=card id=antrian><div class=head><h2>Antrian Courier</h2>"
         "<form method=post action=\"/kirim\">" << hiddenKeadaan(k)
      << "<button class=primary" << (isEmptyCourier(courier) ? " disabled" : "") << ">Kirim berikutnya</button></form></div>"
         "<div class=bar><div class=seg>"
         "<a class=\"btn" << (balik ? "" : " aktif") << "\" href=\"" << escHtml(linkKeadaan(depan, "antrian")) << "\">Depan &rarr; Belakang</a>"
         "<a class=\"btn" << (balik ? " aktif" : "") << "\" href=\"" << escHtml(linkKeadaan(belakang, "antrian")) << "\">Belakang &rarr; Depan</a></div>"
         "<span class=kosong>" << hitungCourier(courier) << " permintaan</span></div>";

    if (isEmptyCourier(courier)) {
        o << "<p class=kosong>Antrian kosong. Pilih item di katalog untuk membeli.</p></section>";
        return;
    }
    // Urutan tampil = urutan kirim. Item paling atas selalu yang dikirim berikutnya.
    o << "<table><thead><tr><th>No</th><th>Item</th><th>Hero</th><th class=kanan>Estimasi</th><th></th></tr></thead><tbody>";
    int no = balik ? hitungCourier(courier) : 1;          // nomor = posisi dari depan
    NodeCourier *p = balik ? courier.last : courier.first;
    bool pertama = true;
    while (p != nullptr) {
        o << "<tr" << (pertama ? " class=next" : "") << "><td>" << no << "</td><td>" << escHtml(p->info.item.namaItem)
          << (pertama ? "<span class=badge>Berikutnya</span>" : "") << "</td><td>" << escHtml(p->info.namaHero)
          << "</td><td class=kanan>" << p->info.estimasiWaktu << " detik</td><td class=kanan>"
          << "<form method=post action=\"/batal\">" << hiddenKeadaan(k)
          << "<button name=no value=" << no << " title=\"Batalkan dan kembalikan gold\">Batal</button></form></td></tr>";
        pertama = false;
        p = balik ? p->prev : p->next;
        no += balik ? -1 : 1;
    }
    o << "</tbody></table></section>";
}

static string halaman(Keadaan k) {
    NodeHero *h = cariHero(heroes, k.hero);
    if (h == nullptr) h = heroes;
    k.hero = h->info.namaHero;
    ostringstream o;

    o << "<!DOCTYPE html><html lang=\"id\"><head><meta charset=\"utf-8\">"
         "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
         "<title>Item Shop DOTA 2 - Kelompok 6</title><style>" << CSS << "</style></head><body>"
         "<header class=top><div class=wrap><div><h1>Item Shop <span>DOTA 2</span></h1>"
         "<p>Katalog shop &middot; Courier delivery &middot; Inventory hero</p></div>"
         "<span class=tag>Kelompok 6</span></div></header>";
    if (!pesan.empty()) {
        const char *ikon = (jenisPesan == "ok") ? "&#10003;" : (jenisPesan == "x") ? "&#10005;" : "!";
        o << "<div class=\"pesan wrap\"><div class=\"alert " << jenisPesan << "\" role=status><b>" << ikon << "</b>"
          << escHtml(pesan) << "</div></div>";
        pesan.clear();
        jenisPesan.clear();
    }
    o << "<main class=\"wrap grid\"><div>";
    tulisKatalog(o, k, h);
    tulisTraversal(o, k);
    o << "</div><div>";
    tulisHero(o, k, h);
    tulisInventory(o, k, h);
    tulisAntrian(o, k);
    o << "</div></main></body></html>";
    return o.str();
}

// ===== HTTP =====
static string respons(const string &status, const string &isi, const string &tambahan = "") {
    ostringstream o;
    o << "HTTP/1.1 " << status << "\r\n"
      << "Content-Type: text/html; charset=utf-8\r\n"
      << "Content-Length: " << isi.size() << "\r\n"
      << "Cache-Control: no-store\r\n"
      << "Connection: close\r\n" << tambahan << "\r\n" << isi;
    return o.str();
}

static string proses(const string &metode, const string &path, const string &data) {
    Keadaan k;
    k.hero = ambil(data, "hero");
    k.q = ambil(data, "q");
    k.urut = ambil(data, "urut");
    k.trav = ambil(data, "trav");

    if (metode == "GET" && path == "/") return respons("200 OK", halaman(k));

    if (metode == "POST") {
        string out, bagian;
        bool dikenal = true;
        if (path == "/beli") {
            string waktu = ambil(data, "waktu");
            if (isNumber(waktu)) waktuTerakhir = waktu;
            out = jalankan(BELI, ambil(data, "id") + "\n" + k.hero + "\n" + waktu + "\n");
        } else if (path == "/kirim") {
            out = jalankan(k.urut == "balik" ? KIRIM_BELAKANG : KIRIM_DEPAN, "");
            bagian = "antrian";
        } else if (path == "/batal") {
            out = jalankan(BATAL, ambil(data, "no") + "\n");
            bagian = "antrian";
        } else if (path == "/jual") {
            out = jalankan(JUAL, k.hero + "\n" + ambil(data, "id") + "\n");
            bagian = "inventory";
        } else dikenal = false;
        if (dikenal) {
            simpanPesan(out);
            return respons("303 See Other", "", "Location: " + linkKeadaan(k, bagian) + "\r\n");
        }
    }
    return respons("404 Not Found", "<h1>404</h1><a href=\"/\">Kembali</a>");
}

// cek apakah permintaan sudah lengkap. 0 = belum, 1 = lengkap (jawaban diisi), -1 = rusak
static int cekPermintaan(const string &req, string &jawaban) {
    const size_t BATAS = 65536;
    size_t akhirHeader = req.find("\r\n\r\n");
    if (akhirHeader == string::npos) return req.size() > BATAS ? -1 : 0;

    string header = req.substr(0, akhirHeader);
    size_t panjang = 0;
    size_t cl = toLower(header).find("content-length:");
    if (cl != string::npos) panjang = (size_t)atol(header.c_str() + cl + 15);
    if (panjang > BATAS) return -1;
    string isi = req.substr(akhirHeader + 4);
    if (isi.size() < panjang) return 0;
    isi.resize(panjang);

    // baris pertama: "GET /path?query HTTP/1.1"
    istringstream baris(header.substr(0, header.find("\r\n")));
    string metode, target;
    baris >> metode >> target;
    string path = target, query;
    size_t tanya = target.find('?');
    if (tanya != string::npos) { path = target.substr(0, tanya); query = target.substr(tanya + 1); }

    jawaban = proses(metode, path, metode == "POST" ? isi : query);
    return 1;
}

static void kirimSemua(Soket s, const string &data) {
    size_t terkirim = 0;
    while (terkirim < data.size()) {
        int n = send(s, data.c_str() + terkirim, (int)(data.size() - terkirim), FLAG_KIRIM);
        if (n <= 0) return;
        terkirim += n;
    }
}

const int MAKS_KLIEN = 32;
struct Klien {
    bool aktif;
    Soket s;
    string data;
};

int main(int argc, char *argv[]) {
    initUI();
    jedaAktif = false;                 // animasi courier tanpa jeda di web
    isiDataAwalKatalog(katalog);
    createListCourier(courier);
    isiDataHero(heroes);

    int port = 8080;
    if (argc > 1 && isNumber(argv[1])) port = atoi(argv[1]);

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { gagal("Winsock gagal dimulai."); return 1; }
#endif
    Soket server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET) { gagal("Socket gagal dibuat."); return 1; }
#ifndef _WIN32
    int ya = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &ya, sizeof(ya));
#endif
    sockaddr_in alamat;
    memset(&alamat, 0, sizeof(alamat));
    alamat.sin_family = AF_INET;
    alamat.sin_port = htons((unsigned short)port);
    alamat.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // hanya bisa dibuka dari komputer ini
    if (bind(server, (sockaddr *)&alamat, sizeof(alamat)) != 0 || listen(server, 16) != 0) {
        gagal("Port " + angkaKeString(port) + " sedang dipakai. Coba port lain, misalnya: dota2-web 8081");
        return 1;
    }

    string url = "http://localhost:" + angkaKeString(port);
    judul("DOTA 2 - ITEM SHOP (VERSI WEB)");
    sukses("Website berjalan di " + url);
    info("Biarkan jendela ini terbuka. Tekan Ctrl+C untuk berhenti.");
#ifdef _WIN32
    system(("start \"\" " + url).c_str());   // buka browser otomatis
#endif

    Klien klien[MAKS_KLIEN];
    for (int i = 0; i < MAKS_KLIEN; i++) klien[i].aktif = false;

    while (true) {
        fd_set baca;
        FD_ZERO(&baca);
        FD_SET(server, &baca);
        Soket maks = server;
        for (int i = 0; i < MAKS_KLIEN; i++)
            if (klien[i].aktif) { FD_SET(klien[i].s, &baca); if (klien[i].s > maks) maks = klien[i].s; }
        if (select((int)maks + 1, &baca, nullptr, nullptr, nullptr) < 0) continue;

        if (FD_ISSET(server, &baca)) {
            Soket c = accept(server, nullptr, nullptr);
            if (c != INVALID_SOCKET) {
                int slot = -1;
                for (int i = 0; i < MAKS_KLIEN && slot < 0; i++) if (!klien[i].aktif) slot = i;
                if (slot < 0) tutupSoket(c);
                else { klien[slot].aktif = true; klien[slot].s = c; klien[slot].data.clear(); }
            }
        }

        for (int i = 0; i < MAKS_KLIEN; i++) {
            if (!klien[i].aktif || !FD_ISSET(klien[i].s, &baca)) continue;
            char buf[4096];
            int n = recv(klien[i].s, buf, sizeof(buf), 0);
            bool selesai = (n <= 0);
            if (!selesai) {
                klien[i].data.append(buf, n);
                string jawaban;
                int status = cekPermintaan(klien[i].data, jawaban);
                if (status == 1) kirimSemua(klien[i].s, jawaban);
                if (status != 0) selesai = true;
            }
            if (selesai) {
                tutupSoket(klien[i].s);
                klien[i].aktif = false;
                klien[i].data.clear();
            }
        }
    }
}
