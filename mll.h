#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ======================================================
   PENGELOLAAN BUILD ITEM HERO MOBILE LEGENDS
   MULTI LINKED LIST TIPE B
   Parent : Hero   (Single Linked List)
   Child  : Item   (Single Linked List)
   Relasi : Build  (Single Linked List, tiap elemen punya
            pointer ke Hero dan pointer ke Item)
   Hubungan Many to Many: satu hero memakai banyak item,
   satu item dipakai banyak hero.
   ====================================================== */

const int MAX_ITEM_PER_HERO = 6;   // batas item pada satu build hero

/* ---------- status hasil operasi relasi ---------- */
enum StatusRelasi {
    REL_OK = 0,
    REL_HERO_TIDAK_ADA,
    REL_ITEM_TIDAK_ADA,
    REL_SUDAH_ADA,
    REL_BELUM_ADA,
    REL_BUILD_PENUH,
    REL_SLOT_TERPAKAI,
    REL_INPUT_TIDAK_VALID
};

/* ---------- ADT PARENT (Hero) ---------- */
struct InfoHero {
    int id;
    string nama;
    string role;
    int kesulitan;      // 1 sampai 5
};
typedef struct ElmHero *adrHero;
struct ElmHero {
    InfoHero info;
    adrHero next;
};
struct ListHero {
    adrHero first;
};

/* ---------- ADT CHILD (Item) ---------- */
struct InfoItem {
    int id;
    string nama;
    string kategori;
    int harga;          // dalam gold
};
typedef struct ElmItem *adrItem;
struct ElmItem {
    InfoItem info;
    adrItem next;
};
struct ListItem {
    adrItem first;
};

/* ---------- ADT RELASI (Build) ---------- */
struct InfoRelasi {
    int slot;           // urutan slot item pada build (1 sampai 6)
    int prioritas;      // urutan prioritas beli (1 sampai 6)
};
typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    InfoRelasi info;
    adrHero hero;       // pointer ke parent
    adrItem item;       // pointer ke child
    adrRelasi next;
};
struct ListRelasi {
    adrRelasi first;
};

/* ======================================================
   CREATE LIST DAN CREATE ELEMEN
   ====================================================== */
void createListHero(ListHero &LH);
void createListItem(ListItem &LI);
void createListRelasi(ListRelasi &LR);
adrHero createElmHero(InfoHero x);
adrItem createElmItem(InfoItem x);
adrRelasi createElmRelasi(InfoRelasi x, adrHero H, adrItem I);

/* ======================================================
   (a) (b) (c) INSERT
   ====================================================== */
bool insertLastHero(ListHero &LH, adrHero P);                         // a
bool insertLastItem(ListItem &LI, adrItem P);                         // b
int  insertRelasi(ListRelasi &LR, ListHero LH, ListItem LI,
                  int idHero, int idItem, InfoRelasi x);              // c

/* ======================================================
   (d) (e) (f) DELETE
   ====================================================== */
bool deleteHero(ListHero &LH, ListRelasi &LR, int idHero);            // d
bool deleteItem(ListItem &LI, ListRelasi &LR, int idItem);            // e
bool deleteRelasi(ListRelasi &LR, int idHero, int idItem);            // f

/* ======================================================
   (g) (h) (i) FIND
   ====================================================== */
adrHero   findHero(ListHero LH, int idHero);                          // g
adrItem   findItem(ListItem LI, int idItem);                          // h
adrRelasi findRelasi(ListRelasi LR, int idHero, int idItem);          // i

/* ======================================================
   (j) (k) SHOW LIST
   ====================================================== */
void showAllHero(ListHero LH);                                        // j
void showAllItem(ListItem LI);                                        // k

/* ======================================================
   (l) .. (o) SHOW RELASI
   ====================================================== */
bool showItemDariHero(ListHero LH, ListRelasi LR, int idHero);        // l
bool showHeroDariItem(ListItem LI, ListRelasi LR, int idItem);        // m
void showSemuaHeroBesertaItem(ListHero LH, ListRelasi LR);            // n
void showSemuaItemBesertaHero(ListItem LI, ListRelasi LR);            // o

/* ======================================================
   (p) .. (s) COUNT
   ====================================================== */
int countItemPadaHero(ListRelasi LR, int idHero);                     // p
int countHeroPadaItem(ListRelasi LR, int idItem);                     // q
int countItemTanpaHero(ListItem LI, ListRelasi LR);                   // r
int countHeroTanpaItem(ListHero LH, ListRelasi LR);                   // s

/* ======================================================
   (t) EDIT RELASI
   ====================================================== */
int gantiItemPadaHero(ListRelasi &LR, ListHero LH, ListItem LI,
                      int idHero, int idItemLama, int idItemBaru);    // t (ganti child)
int gantiHeroPadaItem(ListRelasi &LR, ListHero LH, ListItem LI,
                      int idItem, int idHeroLama, int idHeroBaru);    // t (ganti parent)
int editInfoRelasi(ListRelasi &LR, ListHero LH, ListItem LI,
                   int idHero, int idItem, InfoRelasi baru);          // tambahan

/* ======================================================
   FUNGSI BANTU
   ====================================================== */
bool slotTerpakai(ListRelasi LR, adrHero H, int slot, adrRelasi kecuali);
void hapusRelasiByHero(ListRelasi &LR, adrHero H);
void hapusRelasiByItem(ListRelasi &LR, adrItem I);

#endif // MLL_H_INCLUDED
