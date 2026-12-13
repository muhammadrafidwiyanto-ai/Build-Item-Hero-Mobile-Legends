#include "mll.h"
#include <limits>

/* ======================================================
   DATA AWAL UNTUK DEMO (data contoh, boleh disesuaikan)
   ====================================================== */
void isiDataAwal(ListHero &LH, ListItem &LI, ListRelasi &LR) {
    InfoHero h[5] = {
        {1, "Layla",   "Marksman", 1},
        {2, "Tigreal", "Tank",     2},
        {3, "Eudora",  "Mage",     2},
        {4, "Zilong",  "Fighter",  3},
        {5, "Gusion",  "Assassin", 4}
    };
    for (int i = 0; i < 5; i++) insertLastHero(LH, createElmHero(h[i]));

    InfoItem it[8] = {
        {1, "Blade of Despair",    "Attack",   3010},
        {2, "Berserker's Fury",    "Attack",   2250},
        {3, "Wind of Nature",      "Attack",   1860},
        {4, "Lightning Truncheon", "Magic",    2250},
        {5, "Divine Glaive",       "Magic",    2000},
        {6, "Athena's Shield",     "Defense",  2000},
        {7, "Immortality",         "Defense",  2120},
        {8, "Warrior Boots",       "Movement",  720}
    };
    for (int i = 0; i < 8; i++) insertLastItem(LI, createElmItem(it[i]));

    // idHero, idItem, {slot, prioritas}
    insertRelasi(LR, LH, LI, 1, 1, {1, 1});
    insertRelasi(LR, LH, LI, 1, 2, {2, 2});
    insertRelasi(LR, LH, LI, 2, 6, {1, 1});
    insertRelasi(LR, LH, LI, 2, 7, {2, 2});
    insertRelasi(LR, LH, LI, 2, 8, {3, 3});
    insertRelasi(LR, LH, LI, 3, 4, {1, 1});
    insertRelasi(LR, LH, LI, 3, 5, {2, 2});
    insertRelasi(LR, LH, LI, 4, 1, {1, 1});
    insertRelasi(LR, LH, LI, 4, 8, {2, 2});
}

/* ======================================================
   FUNGSI INPUT (validasi agar program tidak error)
   ====================================================== */
string bacaTeks(const string &label) {
    string s;
    do {
        cout << label;
        getline(cin, s);
        if (s.empty()) cout << "Input tidak boleh kosong." << endl;
    } while (s.empty());
    return s;
}

int bacaInt(const string &label) {
    int x;
    cout << label;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus angka. Ulangi: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

int bacaIntRentang(const string &label, int minimal, int maksimal) {
    int x = bacaInt(label);
    while (x < minimal || x > maksimal) {
        cout << "Nilai harus " << minimal << " sampai " << maksimal << "." << endl;
        x = bacaInt(label);
    }
    return x;
}

void cetakStatus(int status) {
    switch (status) {
        case REL_OK:               cout << "Berhasil." << endl; break;
        case REL_HERO_TIDAK_ADA:   cout << "Gagal: hero tidak ditemukan." << endl; break;
        case REL_ITEM_TIDAK_ADA:   cout << "Gagal: item tidak ditemukan." << endl; break;
        case REL_SUDAH_ADA:        cout << "Gagal: hero dan item tersebut sudah berelasi." << endl; break;
        case REL_BELUM_ADA:        cout << "Gagal: relasi hero dan item tersebut belum ada." << endl; break;
        case REL_BUILD_PENUH:      cout << "Gagal: build hero sudah penuh (maks "
                                        << MAX_ITEM_PER_HERO << " item)." << endl; break;
        case REL_SLOT_TERPAKAI:    cout << "Gagal: slot sudah dipakai item lain pada hero tersebut." << endl; break;
        case REL_INPUT_TIDAK_VALID:cout << "Gagal: slot dan prioritas harus 1 sampai "
                                        << MAX_ITEM_PER_HERO << "." << endl; break;
        default: cout << "Status tidak dikenal." << endl;
    }
}

/* ======================================================
   MENU
   ====================================================== */
void menuHero(ListHero &LH, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA LIST PARENT (HERO) ===" << endl;
        cout << "1. Insert hero\n2. Delete hero\n3. Find hero\n4. Show all hero\n0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        if (p == 1) {
            InfoHero x;
            x.id = bacaInt("ID hero          : ");
            x.nama = bacaTeks("Nama hero        : ");
            x.role = bacaTeks("Role             : ");
            x.kesulitan = bacaIntRentang("Kesulitan (1-5)  : ", 1, 5);
            adrHero P = createElmHero(x);
            if (insertLastHero(LH, P)) {
                cout << "Hero berhasil ditambahkan." << endl;
            } else {
                delete P;
                cout << "Gagal: ID hero sudah ada." << endl;
            }
        } else if (p == 2) {
            int id = bacaInt("ID hero yang dihapus: ");
            if (deleteHero(LH, LR, id)) cout << "Hero beserta relasinya berhasil dihapus." << endl;
            else cout << "Hero tidak ditemukan." << endl;
        } else if (p == 3) {
            int id = bacaInt("ID hero yang dicari: ");
            adrHero H = findHero(LH, id);
            if (H != NULL) {
                cout << "Ditemukan: " << H->info.nama << " | " << H->info.role
                     << " | kesulitan " << H->info.kesulitan << endl;
            } else cout << "Hero tidak ditemukan." << endl;
        } else if (p == 4) {
            showAllHero(LH);
        }
    } while (p != 0);
}

void menuItem(ListItem &LI, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA LIST CHILD (ITEM) ===" << endl;
        cout << "1. Insert item\n2. Delete item\n3. Find item\n4. Show all item\n0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        if (p == 1) {
            InfoItem x;
            x.id = bacaInt("ID item          : ");
            x.nama = bacaTeks("Nama item        : ");
            x.kategori = bacaTeks("Kategori         : ");
            x.harga = bacaInt("Harga (gold)     : ");
            while (x.harga < 0) {
                cout << "Harga tidak boleh negatif." << endl;
                x.harga = bacaInt("Harga (gold)     : ");
            }
            adrItem P = createElmItem(x);
            if (insertLastItem(LI, P)) {
                cout << "Item berhasil ditambahkan." << endl;
            } else {
                delete P;
                cout << "Gagal: ID item sudah ada." << endl;
            }
        } else if (p == 2) {
            int id = bacaInt("ID item yang dihapus: ");
            if (deleteItem(LI, LR, id)) cout << "Item beserta relasinya berhasil dihapus." << endl;
            else cout << "Item tidak ditemukan." << endl;
        } else if (p == 3) {
            int id = bacaInt("ID item yang dicari: ");
            adrItem I = findItem(LI, id);
            if (I != NULL) {
                cout << "Ditemukan: " << I->info.nama << " | " << I->info.kategori
                     << " | " << I->info.harga << " gold" << endl;
            } else cout << "Item tidak ditemukan." << endl;
        } else if (p == 4) {
            showAllItem(LI);
        }
    } while (p != 0);
}

void menuRelasi(ListHero &LH, ListItem &LI, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA RELASI (BUILD ITEM) ===" << endl;
        cout << "1. Insert relasi (pasang item ke hero)" << endl;
        cout << "2. Delete relasi" << endl;
        cout << "3. Cek apakah hero dan item berelasi" << endl;
        cout << "4. Ganti item pada hero (ganti child)" << endl;
        cout << "5. Ganti hero pada item (ganti parent)" << endl;
        cout << "6. Edit slot dan prioritas relasi" << endl;
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        if (p == 1) {
            int h = bacaInt("ID hero          : ");
            int i = bacaInt("ID item          : ");
            InfoRelasi x;
            x.slot = bacaInt("Slot (1-6)       : ");
            x.prioritas = bacaInt("Prioritas (1-6)  : ");
            cetakStatus(insertRelasi(LR, LH, LI, h, i, x));
        } else if (p == 2) {
            int h = bacaInt("ID hero          : ");
            int i = bacaInt("ID item          : ");
            if (deleteRelasi(LR, h, i)) cout << "Relasi berhasil dihapus." << endl;
            else cout << "Relasi tidak ditemukan." << endl;
        } else if (p == 3) {
            int h = bacaInt("ID hero          : ");
            int i = bacaInt("ID item          : ");
            adrRelasi R = findRelasi(LR, h, i);
            if (R != NULL) {
                cout << "ADA: " << R->hero->info.nama << " memakai " << R->item->info.nama
                     << " | slot " << R->info.slot << " | prioritas " << R->info.prioritas << endl;
            } else cout << "TIDAK ADA relasi antara hero dan item tersebut." << endl;
        } else if (p == 4) {
            int h = bacaInt("ID hero          : ");
            int lama = bacaInt("ID item lama     : ");
            int baru = bacaInt("ID item baru     : ");
            cetakStatus(gantiItemPadaHero(LR, LH, LI, h, lama, baru));
        } else if (p == 5) {
            int i = bacaInt("ID item          : ");
            int lama = bacaInt("ID hero lama     : ");
            int baru = bacaInt("ID hero baru     : ");
            cetakStatus(gantiHeroPadaItem(LR, LH, LI, i, lama, baru));
        } else if (p == 6) {
            int h = bacaInt("ID hero          : ");
            int i = bacaInt("ID item          : ");
            InfoRelasi x;
            x.slot = bacaInt("Slot baru (1-6)  : ");
            x.prioritas = bacaInt("Prioritas baru   : ");
            cetakStatus(editInfoRelasi(LR, LH, LI, h, i, x));
        }
    } while (p != 0);
}

void menuTampil(ListHero &LH, ListItem &LI, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== TAMPILKAN DATA RELASI ===" << endl;
        cout << "1. Item dari hero tertentu" << endl;
        cout << "2. Hero dari item tertentu" << endl;
        cout << "3. Semua hero beserta item dan info relasi" << endl;
        cout << "4. Semua item beserta hero dan info relasi" << endl;
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        if (p == 1) {
            int h = bacaInt("ID hero: ");
            if (!showItemDariHero(LH, LR, h)) cout << "Hero tidak ditemukan." << endl;
        } else if (p == 2) {
            int i = bacaInt("ID item: ");
            if (!showHeroDariItem(LI, LR, i)) cout << "Item tidak ditemukan." << endl;
        } else if (p == 3) {
            showSemuaHeroBesertaItem(LH, LR);
        } else if (p == 4) {
            showSemuaItemBesertaHero(LI, LR);
        }
    } while (p != 0);
}

void menuHitung(ListHero &LH, ListItem &LI, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== HITUNG DATA RELASI ===" << endl;
        cout << "1. Jumlah item pada hero tertentu" << endl;
        cout << "2. Jumlah hero pengguna item tertentu" << endl;
        cout << "3. Jumlah item yang belum dipakai hero mana pun" << endl;
        cout << "4. Jumlah hero yang belum punya item" << endl;
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        if (p == 1) {
            int h = bacaInt("ID hero: ");
            adrHero H = findHero(LH, h);
            if (H == NULL) cout << "Hero tidak ditemukan." << endl;
            else cout << H->info.nama << " memiliki " << countItemPadaHero(LR, h) << " item." << endl;
        } else if (p == 2) {
            int i = bacaInt("ID item: ");
            adrItem I = findItem(LI, i);
            if (I == NULL) cout << "Item tidak ditemukan." << endl;
            else cout << I->info.nama << " dipakai " << countHeroPadaItem(LR, i) << " hero." << endl;
        } else if (p == 3) {
            cout << "Item yang belum dipakai hero mana pun:" << endl;
            int n = countItemTanpaHero(LI, LR);
            cout << "Jumlah: " << n << endl;
        } else if (p == 4) {
            cout << "Hero yang belum punya item:" << endl;
            int n = countHeroTanpaItem(LH, LR);
            cout << "Jumlah: " << n << endl;
        }
    } while (p != 0);
}

/* ======================================================
   MAIN
   ====================================================== */
int main() {
    ListHero LH;
    ListItem LI;
    ListRelasi LR;
    createListHero(LH);
    createListItem(LI);
    createListRelasi(LR);
    isiDataAwal(LH, LI, LR);

    int pilih;
    do {
        cout << "\n===== BUILD ITEM HERO MOBILE LEGENDS (MLL TIPE B) =====" << endl;
        cout << "1. Kelola List Parent (Hero)" << endl;
        cout << "2. Kelola List Child (Item)" << endl;
        cout << "3. Kelola Relasi (Build Item)" << endl;
        cout << "4. Tampilkan Data Relasi" << endl;
        cout << "5. Hitung Data Relasi" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInt("Pilih: ");
        if (pilih == 1) menuHero(LH, LR);
        else if (pilih == 2) menuItem(LI, LR);
        else if (pilih == 3) menuRelasi(LH, LI, LR);
        else if (pilih == 4) menuTampil(LH, LI, LR);
        else if (pilih == 5) menuHitung(LH, LI, LR);
    } while (pilih != 0);

    cout << "Program selesai." << endl;
    return 0;
}
