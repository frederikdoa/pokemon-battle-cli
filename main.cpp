#include "pokemon.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

static void inputBerakhir() {
    cout << "\nInput berakhir. Program selesai.\n";
    exit(0);
}

int inputInt(const string &prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal && x <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) inputBerakhir();
        cout << "Input tidak valid (" << minVal << "-" << maxVal << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string inputText(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) inputBerakhir();
        if (s.find_first_not_of(" \t\r\n") != string::npos) return s;
        cout << "Input tidak boleh kosong.\n";
    }
}

adrSkill ambilSkillKe(ListSkill L, int idx) {
    adrSkill P = L.first;
    for (int i = 1; P != nullptr && i < idx; i++) P = P->next;
    return P;
}

adrPokemon ambilPokemonKe(ListPokemon L, int idx) {
    adrPokemon P = L.first;
    for (int i = 1; P != nullptr && i < idx; i++) P = P->next;
    return P;
}

void initSampleData(ListPokemon &master, ListTrainer &LT) {
    adrPokemon charmander = alokasiPokemon({"Charmander", API, 10, 100, 52, 43, 60, 50, 65});
    insertLastSkill(charmander->skill, alokasiSkill({"Scratch", FISIK, 35}));
    insertLastSkill(charmander->skill, alokasiSkill({"Ember", SPESIAL, 40}));
    insertLastPokemon(master, charmander);

    adrPokemon pidgey = alokasiPokemon({"Pidgey", ANGIN, 10, 95, 45, 40, 40, 35, 70});
    insertLastSkill(pidgey->skill, alokasiSkill({"Quick Attack", FISIK, 35}));
    insertLastSkill(pidgey->skill, alokasiSkill({"Gust", SPESIAL, 40}));
    insertLastPokemon(master, pidgey);

    adrPokemon squirtle = alokasiPokemon({"Squirtle", AIR, 10, 105, 48, 65, 50, 64, 43});
    insertLastSkill(squirtle->skill, alokasiSkill({"Tackle", FISIK, 35}));
    insertLastSkill(squirtle->skill, alokasiSkill({"Water Gun", SPESIAL, 40}));
    insertLastPokemon(master, squirtle);

    adrPokemon sandshrew = alokasiPokemon({"Sandshrew", TANAH, 10, 100, 75, 85, 25, 30, 40});
    insertLastSkill(sandshrew->skill, alokasiSkill({"Slash", FISIK, 45}));
    insertLastSkill(sandshrew->skill, alokasiSkill({"Mud Shot", SPESIAL, 35}));
    insertLastPokemon(master, sandshrew);

    adrTrainer ash = alokasiTrainer({"Ash", 4});
    insertLastPokemon(ash->pokemon, salinPokemon(charmander));
    insertLastPokemon(ash->pokemon, salinPokemon(pidgey));
    insertLastTrainer(LT, ash);

    adrTrainer gary = alokasiTrainer({"Gary", 5});
    insertLastPokemon(gary->pokemon, salinPokemon(squirtle));
    insertLastPokemon(gary->pokemon, salinPokemon(sandshrew));
    insertLastTrainer(LT, gary);
}

void menuTrainer(ListTrainer &LT, ListPokemon master) {
    while (true) {
        cout << "\n=== KELOLA TRAINER ===\n"
             << "1. Lihat Trainer\n2. Tambah Trainer\n3. Hapus Trainer\n"
             << "4. Tambah Pokemon ke Trainer\n5. Hapus Pokemon dari Trainer\n"
             << "6. Lihat Tim Trainer\n0. Kembali\n";
        int pilih = inputInt("Pilih: ", 0, 6);
        if (pilih == 0) return;

        if (pilih == 1) {
            printTrainer(LT);
        } else if (pilih == 2) {
            string nama = inputText("Nama Trainer: ");
            if (findTrainer(LT, nama) != nullptr) {
                cout << "Nama Trainer sudah ada.\n";
                continue;
            }
            int badge = inputInt("Jumlah Badge (0-99): ", 0, 99);
            insertLastTrainer(LT, alokasiTrainer({nama, badge}));
            cout << "Trainer ditambahkan.\n";
        } else if (pilih == 3) {
            printTrainer(LT);
            adrTrainer T = findTrainer(LT, inputText("Nama Trainer yang dihapus: "));
            if (T == nullptr) cout << "Trainer tidak ditemukan.\n";
            else {
                deleteTrainer(LT, T);
                cout << "Trainer beserta timnya dihapus.\n";
            }
        } else if (pilih == 4) {
            printTrainer(LT);
            adrTrainer T = findTrainer(LT, inputText("Nama Trainer: "));
            if (T == nullptr) { cout << "Trainer tidak ditemukan.\n"; continue; }
            if (T->pokemon.jumlah >= MAX_POKEMON) { cout << "Tim sudah penuh (max 6).\n"; continue; }

            printPokemon(master);
            adrPokemon M = findPokemon(master, inputText("Nama Pokemon Master: "));
            if (M == nullptr) { cout << "Pokemon tidak ditemukan.\n"; continue; }
            if (findPokemon(T->pokemon, M->info.nama) != nullptr) {
                cout << "Trainer sudah memiliki Pokemon ini.\n";
                continue;
            }
            insertLastPokemon(T->pokemon, salinPokemon(M));
            cout << M->info.nama << " ditambahkan ke " << T->info.nama << ".\n";
        } else if (pilih == 5) {
            printTrainer(LT);
            adrTrainer T = findTrainer(LT, inputText("Nama Trainer: "));
            if (T == nullptr) { cout << "Trainer tidak ditemukan.\n"; continue; }
            printPokemon(T->pokemon);
            adrPokemon P = findPokemon(T->pokemon, inputText("Nama Pokemon yang dihapus: "));
            if (P == nullptr) cout << "Pokemon tidak ditemukan.\n";
            else {
                deletePokemon(T->pokemon, P);
                cout << "Pokemon dihapus dari tim.\n";
            }
        } else if (pilih == 6) {
            printTrainer(LT);
            adrTrainer T = findTrainer(LT, inputText("Nama Trainer: "));
            if (T == nullptr) cout << "Trainer tidak ditemukan.\n";
            else {
                cout << "\nTim " << T->info.nama << ":\n";
                for (adrPokemon P = T->pokemon.first; P != nullptr; P = P->next) {
                    printDetail(P);
                }
            }
        }
    }
}

void menuPokemon(ListPokemon &master, ListTrainer LT) {
    while (true) {
        cout << "\n=== KELOLA POKEMON MASTER ===\n"
             << "1. Lihat Pokemon Master\n2. Detail Pokemon\n3. Tambah Pokemon\n"
             << "4. Hapus Pokemon Master\n5. Tambah Skill\n6. Hapus Skill\n0. Kembali\n";
        int pilih = inputInt("Pilih: ", 0, 6);
        if (pilih == 0) return;

        if (pilih == 1) {
            printPokemon(master);
        } else if (pilih == 2) {
            printPokemon(master);
            adrPokemon P = findPokemon(master, inputText("Nama Pokemon: "));
            if (P == nullptr) cout << "Pokemon tidak ditemukan.\n";
            else printDetail(P);
        } else if (pilih == 3) {
            string nama = inputText("Nama Pokemon: ");
            if (findPokemon(master, nama) != nullptr) {
                cout << "Nama Pokemon sudah ada.\n";
                continue;
            }
            InfoPokemon info;
            info.nama = nama;
            info.elemen = inputInt("Elemen (0:Api, 1:Air, 2:Tanah, 3:Angin): ", 0, 3);
            info.level = inputInt("Level (1-100): ", 1, 100);
            info.hp = inputInt("HP (10-999): ", 10, 999);
            info.attack = inputInt("Attack (1-300): ", 1, 300);
            info.defense = inputInt("Defense (1-300): ", 1, 300);
            info.spAtk = inputInt("Sp.Atk (1-300): ", 1, 300);
            info.spDef = inputInt("Sp.Def (1-300): ", 1, 300);
            info.speed = inputInt("Speed (1-300): ", 1, 300);
            insertLastPokemon(master, alokasiPokemon(info));
            cout << "Pokemon Master ditambahkan.\n";
        } else if (pilih == 4) {
            printPokemon(master);
            adrPokemon P = findPokemon(master, inputText("Nama Pokemon yang dihapus: "));
            if (P == nullptr) cout << "Pokemon tidak ditemukan.\n";
            else {
                hapusPokemonMaster(master, LT, P);
                cout << "Pokemon dihapus dari Master dan semua Trainer.\n";
            }
        } else if (pilih == 5) {
            printPokemon(master);
            adrPokemon P = findPokemon(master, inputText("Nama Pokemon: "));
            if (P == nullptr) { cout << "Pokemon tidak ditemukan.\n"; continue; }
            if (P->skill.jumlah >= MAX_SKILL) { cout << "Skill sudah penuh (max 4).\n"; continue; }

            string namaSkill = inputText("Nama Skill: ");
            if (findSkill(P->skill, namaSkill) != nullptr) {
                cout << "Skill sudah ada di Pokemon ini.\n";
                continue;
            }
            int kat = inputInt("Kategori (0:Fisik, 1:Spesial): ", 0, 1);
            int pwr = inputInt("Power (1-250): ", 1, 250);
            insertLastSkill(P->skill, alokasiSkill({namaSkill, kat, pwr}));
            cout << "Skill ditambahkan.\n";
        } else if (pilih == 6) {
            printPokemon(master);
            adrPokemon P = findPokemon(master, inputText("Nama Pokemon: "));
            if (P == nullptr) { cout << "Pokemon tidak ditemukan.\n"; continue; }
            printSkill(P->skill);
            adrSkill S = findSkill(P->skill, inputText("Nama Skill yang dihapus: "));
            if (S == nullptr) cout << "Skill tidak ditemukan.\n";
            else {
                deleteSkill(P->skill, S);
                cout << "Skill dihapus.\n";
            }
        }
    }
}

void pulihkanTim(ListPokemon L) {
    for (adrPokemon P = L.first; P != nullptr; P = P->next) {
        P->sisaHp = P->info.hp;
    }
}

bool adaYangHidup(ListPokemon L) {
    for (adrPokemon P = L.first; P != nullptr; P = P->next) {
        if (P->sisaHp > 0) return true;
    }
    return false;
}

adrPokemon pilihPokemonHidup(adrTrainer T, adrPokemon sekarang) {
    cout << "\nPilih Pokemon untuk " << T->info.nama << ":\n";
    int i = 1;
    for (adrPokemon P = T->pokemon.first; P != nullptr; P = P->next, i++) {
        cout << "  " << i << ". " << P->info.nama
             << " (HP: " << P->sisaHp << "/" << P->info.hp << ")";
        if (P == sekarang) cout << " [Aktif]";
        if (P->sisaHp <= 0) cout << " [KO]";
        cout << "\n";
    }
    while (true) {
        int idx = inputInt("Nomor Pokemon: ", 1, T->pokemon.jumlah);
        adrPokemon P = ambilPokemonKe(T->pokemon, idx);
        if (P->sisaHp <= 0) cout << "Pokemon sudah KO.\n";
        else if (P == sekarang) cout << "Pokemon sedang bertarung.\n";
        else return P;
    }
}

struct AksiGiliran {
    int jenis;
    InfoSkill skill;
    adrPokemon gantiKe;
};

AksiGiliran pilihAksi(adrTrainer T, adrPokemon aktif) {
    AksiGiliran a = {2, {"Tackle", FISIK, 20}, nullptr};
    cout << "\nGiliran " << T->info.nama << " (" << aktif->info.nama
         << " | HP " << aktif->sisaHp << "/" << aktif->info.hp << ")\n";
    cout << "1. Serang\n2. Guard\n3. Ganti Pokemon\n";

    while (true) {
        a.jenis = inputInt("Aksi: ", 1, 3);
        if (a.jenis == 1) {
            if (aktif->skill.jumlah == 0) {
                cout << "Tidak punya skill, menggunakan Tackle (Fisik, 20).\n";
            } else {
                printSkill(aktif->skill);
                int idx = inputInt("Pilih skill: ", 1, aktif->skill.jumlah);
                a.skill = ambilSkillKe(aktif->skill, idx)->info;
            }
            return a;
        }
        if (a.jenis == 2) return a;

        int hidupLain = 0;
        for (adrPokemon P = T->pokemon.first; P != nullptr; P = P->next) {
            if (P != aktif && P->sisaHp > 0) hidupLain++;
        }
        if (hidupLain == 0) {
            cout << "Tidak ada Pokemon lain yang bisa masuk.\n";
            continue;
        }
        a.gantiKe = pilihPokemonHidup(T, aktif);
        return a;
    }
}

void eksekusiSerang(adrPokemon penyerang, adrPokemon lawan, InfoSkill s, bool lawanGuard) {
    if (penyerang->sisaHp <= 0 || lawan->sisaHp <= 0) return;

    double mult = pengaliElemen(penyerang->info.elemen, lawan->info.elemen);
    int dmg = hitungDamage(penyerang, lawan, s, lawanGuard);
    lawan->sisaHp = (lawan->sisaHp > dmg) ? (lawan->sisaHp - dmg) : 0;

    cout << penyerang->info.nama << " menggunakan " << s.nama
         << " -> " << dmg << " damage";
    if (mult > 1.0) cout << " (Super Efektif!)";
    else if (mult < 1.0) cout << " (Kurang Efektif)";
    if (lawanGuard) cout << " [Guard]";
    cout << " | Sisa HP " << lawan->info.nama << ": " << lawan->sisaHp << "\n";
}

void menuBattle(ListTrainer LT) {
    printTrainer(LT);
    adrTrainer T1 = findTrainer(LT, inputText("Trainer 1: "));
    adrTrainer T2 = findTrainer(LT, inputText("Trainer 2: "));

    if (T1 == nullptr || T2 == nullptr || T1 == T2) {
        cout << "Pilih dua Trainer valid yang berbeda.\n";
        return;
    }
    if (T1->pokemon.jumlah == 0 || T2->pokemon.jumlah == 0) {
        cout << "Kedua Trainer harus memiliki minimal 1 Pokemon.\n";
        return;
    }

    pulihkanTim(T1->pokemon);
    pulihkanTim(T2->pokemon);

    adrPokemon p1 = T1->pokemon.first;
    adrPokemon p2 = T2->pokemon.first;
    int ronde = 1;

    cout << "\n=== BATTLE: " << T1->info.nama << " vs " << T2->info.nama << " ===\n";

    while (adaYangHidup(T1->pokemon) && adaYangHidup(T2->pokemon)) {
        cout << "\n--- Ronde " << ronde++ << " ---\n";
        cout << T1->info.nama << ": " << p1->info.nama << " (" << NAMA_ELEMEN[p1->info.elemen]
             << ") HP " << p1->sisaHp << "/" << p1->info.hp << "\n";
        cout << T2->info.nama << ": " << p2->info.nama << " (" << NAMA_ELEMEN[p2->info.elemen]
             << ") HP " << p2->sisaHp << "/" << p2->info.hp << "\n";

        AksiGiliran a1 = pilihAksi(T1, p1);
        AksiGiliran a2 = pilihAksi(T2, p2);

        cout << "\n";
        if (a1.jenis == 3) {
            p1 = a1.gantiKe;
            cout << T1->info.nama << " mengganti ke " << p1->info.nama << "!\n";
        }
        if (a2.jenis == 3) {
            p2 = a2.gantiKe;
            cout << T2->info.nama << " mengganti ke " << p2->info.nama << "!\n";
        }

        bool g1 = (a1.jenis == 2);
        bool g2 = (a2.jenis == 2);
        if (g1) cout << p1->info.nama << " bersiap Guard!\n";
        if (g2) cout << p2->info.nama << " bersiap Guard!\n";

        bool p1Duluan = (p1->info.speed >= p2->info.speed);
        if (p1Duluan) {
            if (a1.jenis == 1) eksekusiSerang(p1, p2, a1.skill, g2);
            if (a2.jenis == 1) eksekusiSerang(p2, p1, a2.skill, g1);
        } else {
            if (a2.jenis == 1) eksekusiSerang(p2, p1, a2.skill, g1);
            if (a1.jenis == 1) eksekusiSerang(p1, p2, a1.skill, g2);
        }

        if (p1->sisaHp <= 0) {
            cout << p1->info.nama << " KO!\n";
            if (adaYangHidup(T1->pokemon)) p1 = pilihPokemonHidup(T1, nullptr);
        }
        if (p2->sisaHp <= 0) {
            cout << p2->info.nama << " KO!\n";
            if (adaYangHidup(T2->pokemon)) p2 = pilihPokemonHidup(T2, nullptr);
        }
    }

    adrTrainer pemenang = adaYangHidup(T1->pokemon) ? T1 : T2;
    cout << "\n=== PEMENANG: " << pemenang->info.nama << " ===\n";
}

int main() {
    ListPokemon master;
    ListTrainer LT;
    createListPokemon(master);
    createListTrainer(LT);
    initSampleData(master, LT);

    while (true) {
        cout << "\n=== POKEMON BATTLE CLI ===\n"
             << "1. Kelola Trainer\n2. Kelola Pokemon Master\n3. Battle\n0. Keluar\n";
        int pilih = inputInt("Pilih: ", 0, 3);
        if (pilih == 0) break;
        if (pilih == 1) menuTrainer(LT, master);
        else if (pilih == 2) menuPokemon(master, LT);
        else if (pilih == 3) menuBattle(LT);
    }

    clearListTrainer(LT);
    clearListPokemon(master);
    cout << "Program selesai.\n";
    return 0;
}
