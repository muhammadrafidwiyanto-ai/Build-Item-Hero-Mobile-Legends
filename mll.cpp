#include "mll.h"
#include <iomanip>

/* ======================================================
   CREATE LIST DAN CREATE ELEMEN
   ====================================================== */
void createListHero(ListHero &LH) {
    /* I.S. sembarang
       F.S. list hero kosong */
    LH.first = NULL;
}

void createListItem(ListItem &LI) {
    LI.first = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

adrHero createElmHero(InfoHero x) {
    adrHero P = new ElmHero;
    P->info = x;
    P->next = NULL;
    return P;
}

adrItem createElmItem(InfoItem x) {
    adrItem P = new ElmItem;
    P->info = x;
    P->next = NULL;
    return P;
}

adrRelasi createElmRelasi(InfoRelasi x, adrHero H, adrItem I) {
    adrRelasi R = new ElmRelasi;
    R->info = x;
    R->hero = H;
    R->item = I;
    R->next = NULL;
    return R;
}

/* ======================================================
   FUNGSI BANTU
   ====================================================== */
bool slotTerpakai(ListRelasi LR, adrHero H, int slot, adrRelasi kecuali) {
    /* true jika hero H sudah memakai 'slot' pada relasi lain
       (relasi 'kecuali' diabaikan, dipakai saat edit) */
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->hero == H && R != kecuali && R->info.slot == slot) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void hapusRelasiByHero(ListRelasi &LR, adrHero H) {
    /* menghapus semua relasi yang menunjuk hero H */
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL) {
        if (R->hero == H) {
            adrRelasi hapus = R;
            R = R->next;
            if (prec == NULL) {
                LR.first = R;
            } else {
                prec->next = R;
            }
            delete hapus;
        } else {
            prec = R;
            R = R->next;
        }
    }
}

void hapusRelasiByItem(ListRelasi &LR, adrItem I) {
    /* menghapus semua relasi yang menunjuk item I */
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL) {
        if (R->item == I) {
            adrRelasi hapus = R;
            R = R->next;
            if (prec == NULL) {
                LR.first = R;
            } else {
                prec->next = R;
            }
            delete hapus;
        } else {
            prec = R;
            R = R->next;
        }
    }
}

/* ======================================================
   (g) (h) (i) FIND
   ====================================================== */
adrHero findHero(ListHero LH, int idHero) {
    /* mengembalikan alamat hero berID idHero, NULL jika tidak ada */
    adrHero P = LH.first;
    while (P != NULL) {
        if (P->info.id == idHero) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrItem findItem(ListItem LI, int idItem) {
    adrItem P = LI.first;
    while (P != NULL) {
        if (P->info.id == idItem) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrRelasi findRelasi(ListRelasi LR, int idHero, int idItem) {
    /* mengembalikan alamat relasi antara hero dan item tertentu,
       NULL jika keduanya belum berelasi */
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->hero->info.id == idHero && R->item->info.id == idItem) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

/* ======================================================
   (a) (b) (c) INSERT
   ====================================================== */
bool insertLastHero(ListHero &LH, adrHero P) {
    /* F.S. P menjadi elemen terakhir LH.
       false jika ID hero sudah ada (P tidak dimasukkan) */
    if (findHero(LH, P->info.id) != NULL) {
        return false;
    }
    if (LH.first == NULL) {
        LH.first = P;
    } else {
        adrHero Q = LH.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool insertLastItem(ListItem &LI, adrItem P) {
    if (findItem(LI, P->info.id) != NULL) {
        return false;
    }
    if (LI.first == NULL) {
        LI.first = P;
    } else {
        adrItem Q = LI.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

int insertRelasi(ListRelasi &LR, ListHero LH, ListItem LI,
                 int idHero, int idItem, InfoRelasi x) {
    /* memasang item ke build hero.
       Syarat: hero dan item ada, belum berelasi, build belum penuh
       (maks 6 item), slot dan prioritas bernilai 1 sampai 6,
       slot belum dipakai item lain pada hero yang sama. */
    adrHero H = findHero(LH, idHero);
    if (H == NULL) return REL_HERO_TIDAK_ADA;
    adrItem I = findItem(LI, idItem);
    if (I == NULL) return REL_ITEM_TIDAK_ADA;
    if (x.slot < 1 || x.slot > MAX_ITEM_PER_HERO ||
        x.prioritas < 1 || x.prioritas > MAX_ITEM_PER_HERO) {
        return REL_INPUT_TIDAK_VALID;
    }
    if (findRelasi(LR, idHero, idItem) != NULL) return REL_SUDAH_ADA;
    if (countItemPadaHero(LR, idHero) >= MAX_ITEM_PER_HERO) return REL_BUILD_PENUH;
    if (slotTerpakai(LR, H, x.slot, NULL)) return REL_SLOT_TERPAKAI;

    adrRelasi R = createElmRelasi(x, H, I);
    if (LR.first == NULL) {
        LR.first = R;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    return REL_OK;
}

/* ======================================================
   (d) (e) (f) DELETE
   ====================================================== */
bool deleteHero(ListHero &LH, ListRelasi &LR, int idHero) {
    /* F.S. hero dihapus dari LH. Semua relasi miliknya dihapus
       terlebih dahulu agar tidak ada pointer menggantung.
       Elemen item tidak ikut terhapus. */
    adrHero P = LH.first;
    adrHero prec = NULL;
    while (P != NULL && P->info.id != idHero) {
        prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    hapusRelasiByHero(LR, P);
    if (prec == NULL) {
        LH.first = P->next;
    } else {
        prec->next = P->next;
    }
    delete P;
    return true;
}

bool deleteItem(ListItem &LI, ListRelasi &LR, int idItem) {
    /* sama seperti deleteHero: relasi milik item dihapus dulu,
       elemen hero tetap ada */
    adrItem P = LI.first;
    adrItem prec = NULL;
    while (P != NULL && P->info.id != idItem) {
        prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    hapusRelasiByItem(LR, P);
    if (prec == NULL) {
        LI.first = P->next;
    } else {
        prec->next = P->next;
    }
    delete P;
    return true;
}

bool deleteRelasi(ListRelasi &LR, int idHero, int idItem) {
    /* hanya elemen relasi yang dihapus, hero dan item tetap ada */
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL &&
           !(R->hero->info.id == idHero && R->item->info.id == idItem)) {
        prec = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;
    }
    if (prec == NULL) {
        LR.first = R->next;
    } else {
        prec->next = R->next;
    }
    delete R;
    return true;
}

/* ======================================================
   (j) (k) SHOW LIST
   ====================================================== */
void showAllHero(ListHero LH) {
    if (LH.first == NULL) {
        cout << "  (List hero kosong)" << endl;
        return;
    }
    cout << left << setw(5) << "No" << setw(6) << "ID" << setw(16) << "Nama"
         << setw(12) << "Role" << setw(10) << "Kesulitan" << endl;
    cout << string(49, '-') << endl;
    int no = 1;
    adrHero P = LH.first;
    while (P != NULL) {
        cout << left << setw(5) << no << setw(6) << P->info.id
             << setw(16) << P->info.nama << setw(12) << P->info.role
             << setw(10) << P->info.kesulitan << endl;
        no++;
        P = P->next;
    }
}

void showAllItem(ListItem LI) {
    if (LI.first == NULL) {
        cout << "  (List item kosong)" << endl;
        return;
    }
    cout << left << setw(5) << "No" << setw(6) << "ID" << setw(24) << "Nama"
         << setw(12) << "Kategori" << setw(10) << "Harga" << endl;
    cout << string(57, '-') << endl;
    int no = 1;
    adrItem P = LI.first;
    while (P != NULL) {
        cout << left << setw(5) << no << setw(6) << P->info.id
             << setw(24) << P->info.nama << setw(12) << P->info.kategori
             << setw(10) << P->info.harga << endl;
        no++;
        P = P->next;
    }
}

/* ======================================================
   (l) .. (o) SHOW RELASI
   ====================================================== */
bool showItemDariHero(ListHero LH, ListRelasi LR, int idHero) {
    /* menampilkan item pada build hero tertentu.
       false jika hero tidak ditemukan */
    adrHero H = findHero(LH, idHero);
    if (H == NULL) {
        return false;
    }
    cout << "Build hero " << H->info.nama << " (" << H->info.role << ")" << endl;
    int jumlah = 0;
    int total = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->hero == H) {
            if (jumlah == 0) {
                cout << left << setw(6) << "Slot" << setw(10) << "Prioritas"
                     << setw(24) << "Item" << setw(12) << "Kategori"
                     << setw(8) << "Harga" << endl;
                cout << string(60, '-') << endl;
            }
            cout << left << setw(6) << R->info.slot << setw(10) << R->info.prioritas
                 << setw(24) << R->item->info.nama << setw(12) << R->item->info.kategori
                 << setw(8) << R->item->info.harga << endl;
            total += R->item->info.harga;
            jumlah++;
        }
        R = R->next;
    }
    if (jumlah == 0) {
        cout << "  (Hero ini belum punya item)" << endl;
    } else {
        cout << "Jumlah item : " << jumlah << " dari " << MAX_ITEM_PER_HERO << endl;
        cout << "Total harga : " << total << " gold" << endl;
    }
    return true;
}

bool showHeroDariItem(ListItem LI, ListRelasi LR, int idItem) {
    /* menampilkan hero yang memakai item tertentu.
       false jika item tidak ditemukan */
    adrItem I = findItem(LI, idItem);
    if (I == NULL) {
        return false;
    }
    cout << "Hero pengguna item " << I->info.nama << " (" << I->info.kategori << ")" << endl;
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->item == I) {
            if (jumlah == 0) {
                cout << left << setw(6) << "ID" << setw(16) << "Hero"
                     << setw(12) << "Role" << setw(6) << "Slot" << endl;
                cout << string(40, '-') << endl;
            }
            cout << left << setw(6) << R->hero->info.id << setw(16) << R->hero->info.nama
                 << setw(12) << R->hero->info.role << setw(6) << R->info.slot << endl;
            jumlah++;
        }
        R = R->next;
    }
    if (jumlah == 0) {
        cout << "  (Item ini belum dipakai hero mana pun)" << endl;
    }
    return true;
}

void showSemuaHeroBesertaItem(ListHero LH, ListRelasi LR) {
    /* setiap hero ditampilkan, di bawahnya item build beserta info relasi */
    if (LH.first == NULL) {
        cout << "  (List hero kosong)" << endl;
        return;
    }
    adrHero H = LH.first;
    while (H != NULL) {
        cout << "[" << H->info.id << "] " << H->info.nama << " - " << H->info.role
             << " (kesulitan " << H->info.kesulitan << ")" << endl;
        bool ada = false;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->hero == H) {
                cout << "     Slot " << R->info.slot << " | Prioritas " << R->info.prioritas
                     << " | " << R->item->info.nama
                     << " (" << R->item->info.kategori << ", "
                     << R->item->info.harga << " gold)" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "     (belum punya item)" << endl;
        }
        H = H->next;
    }
}

void showSemuaItemBesertaHero(ListItem LI, ListRelasi LR) {
    /* setiap item ditampilkan, di bawahnya hero pengguna beserta info relasi */
    if (LI.first == NULL) {
        cout << "  (List item kosong)" << endl;
        return;
    }
    adrItem I = LI.first;
    while (I != NULL) {
        cout << "[" << I->info.id << "] " << I->info.nama << " - " << I->info.kategori
             << " (" << I->info.harga << " gold)" << endl;
        bool ada = false;
        adrRelasi R = LR.first;
        while (R != NULL) {
            if (R->item == I) {
                cout << "     Hero " << R->hero->info.nama
                     << " (" << R->hero->info.role << ")"
                     << " | Slot " << R->info.slot
                     << " | Prioritas " << R->info.prioritas << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "     (belum dipakai hero mana pun)" << endl;
        }
        I = I->next;
    }
}

/* ======================================================
   (p) .. (s) COUNT
   ====================================================== */
int countItemPadaHero(ListRelasi LR, int idHero) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->hero->info.id == idHero) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countHeroPadaItem(ListRelasi LR, int idItem) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->item->info.id == idItem) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countItemTanpaHero(ListItem LI, ListRelasi LR) {
    /* menghitung item yang belum dipakai hero mana pun,
       nama item tersebut ikut ditampilkan */
    int jumlah = 0;
    adrItem I = LI.first;
    while (I != NULL) {
        if (countHeroPadaItem(LR, I->info.id) == 0) {
            cout << "  - " << I->info.nama << endl;
            jumlah++;
        }
        I = I->next;
    }
    return jumlah;
}

int countHeroTanpaItem(ListHero LH, ListRelasi LR) {
    /* menghitung hero yang belum punya item,
       nama hero tersebut ikut ditampilkan */
    int jumlah = 0;
    adrHero H = LH.first;
    while (H != NULL) {
        if (countItemPadaHero(LR, H->info.id) == 0) {
            cout << "  - " << H->info.nama << endl;
            jumlah++;
        }
        H = H->next;
    }
    return jumlah;
}

/* ======================================================
   (t) EDIT RELASI
   ====================================================== */
int gantiItemPadaHero(ListRelasi &LR, ListHero LH, ListItem LI,
                      int idHero, int idItemLama, int idItemBaru) {
    /* mengganti child dari parent tertentu: pointer item pada relasi
       (hero, itemLama) dipindah ke itemBaru. Elemen relasi tidak dihapus. */
    if (findHero(LH, idHero) == NULL) return REL_HERO_TIDAK_ADA;
    adrItem baru = findItem(LI, idItemBaru);
    if (baru == NULL) return REL_ITEM_TIDAK_ADA;
    adrRelasi R = findRelasi(LR, idHero, idItemLama);
    if (R == NULL) return REL_BELUM_ADA;
    if (idItemLama == idItemBaru) return REL_SUDAH_ADA;
    if (findRelasi(LR, idHero, idItemBaru) != NULL) return REL_SUDAH_ADA;
    R->item = baru;
    return REL_OK;
}

int gantiHeroPadaItem(ListRelasi &LR, ListHero LH, ListItem LI,
                      int idItem, int idHeroLama, int idHeroBaru) {
    /* mengganti parent dari child tertentu: pointer hero pada relasi
       (heroLama, item) dipindah ke heroBaru. Elemen relasi tidak dihapus. */
    if (findItem(LI, idItem) == NULL) return REL_ITEM_TIDAK_ADA;
    adrHero baru = findHero(LH, idHeroBaru);
    if (baru == NULL) return REL_HERO_TIDAK_ADA;
    adrRelasi R = findRelasi(LR, idHeroLama, idItem);
    if (R == NULL) return REL_BELUM_ADA;
    if (idHeroLama == idHeroBaru) return REL_SUDAH_ADA;
    if (findRelasi(LR, idHeroBaru, idItem) != NULL) return REL_SUDAH_ADA;
    if (countItemPadaHero(LR, idHeroBaru) >= MAX_ITEM_PER_HERO) return REL_BUILD_PENUH;
    if (slotTerpakai(LR, baru, R->info.slot, NULL)) return REL_SLOT_TERPAKAI;
    R->hero = baru;
    return REL_OK;
}

int editInfoRelasi(ListRelasi &LR, ListHero LH, ListItem LI,
                   int idHero, int idItem, InfoRelasi baru) {
    /* mengubah slot dan prioritas pada relasi tertentu */
    adrHero H = findHero(LH, idHero);
    if (H == NULL) return REL_HERO_TIDAK_ADA;
    if (findItem(LI, idItem) == NULL) return REL_ITEM_TIDAK_ADA;
    adrRelasi R = findRelasi(LR, idHero, idItem);
    if (R == NULL) return REL_BELUM_ADA;
    if (baru.slot < 1 || baru.slot > MAX_ITEM_PER_HERO ||
        baru.prioritas < 1 || baru.prioritas > MAX_ITEM_PER_HERO) {
        return REL_INPUT_TIDAK_VALID;
    }
    if (slotTerpakai(LR, H, baru.slot, R)) return REL_SLOT_TERPAKAI;
    R->info = baru;
    return REL_OK;
}
