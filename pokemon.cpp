#include "pokemon.h"
#include <iostream>
#include <cctype>
using namespace std;

string kecil(string s) {
    for (char &c : s) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return s;
}

void createListSkill(ListSkill &L) {
    L.first = nullptr;
    L.jumlah = 0;
}

adrSkill alokasiSkill(InfoSkill x) {
    adrSkill P = new ElmSkill;
    P->info = x;
    P->next = nullptr;
    return P;
}

void insertLastSkill(ListSkill &L, adrSkill P) {
    if (L.jumlah >= MAX_SKILL || P == nullptr) return;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrSkill Q = L.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = P;
    }
    L.jumlah++;
}

adrSkill findSkill(ListSkill L, string nama) {
    string target = kecil(nama);
    for (adrSkill P = L.first; P != nullptr; P = P->next) {
        if (kecil(P->info.nama) == target) return P;
    }
    return nullptr;
}

void deleteSkill(ListSkill &L, adrSkill P) {
    if (L.first == nullptr || P == nullptr) return;
    if (L.first == P) {
        L.first = P->next;
    } else {
        adrSkill prev = L.first;
        while (prev->next != nullptr && prev->next != P) prev = prev->next;
        if (prev->next != P) return;
        prev->next = P->next;
    }
    delete P;
    L.jumlah--;
}

void clearListSkill(ListSkill &L) {
    while (L.first != nullptr) {
        deleteSkill(L, L.first);
    }
}

void printSkill(ListSkill L) {
    if (L.first == nullptr) {
        cout << "  (Belum ada skill)\n";
        return;
    }
    int i = 1;
    for (adrSkill P = L.first; P != nullptr; P = P->next, i++) {
        cout << "  " << i << ". " << P->info.nama
             << " [" << NAMA_KATEGORI[P->info.kategori]
             << ", Power: " << P->info.power << "]\n";
    }
}

void createListPokemon(ListPokemon &L) {
    L.first = nullptr;
    L.jumlah = 0;
}

adrPokemon alokasiPokemon(InfoPokemon x) {
    adrPokemon P = new ElmPokemon;
    P->info = x;
    P->sisaHp = x.hp;
    createListSkill(P->skill);
    P->next = nullptr;
    return P;
}

void insertLastPokemon(ListPokemon &L, adrPokemon P) {
    if (P == nullptr) return;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrPokemon Q = L.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = P;
    }
    L.jumlah++;
}

adrPokemon findPokemon(ListPokemon L, string nama) {
    string target = kecil(nama);
    for (adrPokemon P = L.first; P != nullptr; P = P->next) {
        if (kecil(P->info.nama) == target) return P;
    }
    return nullptr;
}

void deletePokemon(ListPokemon &L, adrPokemon P) {
    if (L.first == nullptr || P == nullptr) return;
    if (L.first == P) {
        L.first = P->next;
    } else {
        adrPokemon prev = L.first;
        while (prev->next != nullptr && prev->next != P) prev = prev->next;
        if (prev->next != P) return;
        prev->next = P->next;
    }
    clearListSkill(P->skill);
    delete P;
    L.jumlah--;
}

void clearListPokemon(ListPokemon &L) {
    while (L.first != nullptr) {
        deletePokemon(L, L.first);
    }
}

void printPokemon(ListPokemon L) {
    if (L.first == nullptr) {
        cout << "  (Belum ada Pokemon)\n";
        return;
    }
    int i = 1;
    for (adrPokemon P = L.first; P != nullptr; P = P->next, i++) {
        cout << "  " << i << ". " << P->info.nama
             << " (" << NAMA_ELEMEN[P->info.elemen]
             << ", Lv." << P->info.level
             << ", HP:" << P->info.hp << ")\n";
    }
}

void printDetail(adrPokemon P) {
    if (P == nullptr) return;
    cout << "\n--- " << P->info.nama << " (" << NAMA_ELEMEN[P->info.elemen] << ") ---\n";
    cout << "Level: " << P->info.level << " | HP: " << P->info.hp << "\n";
    cout << "ATK: " << P->info.attack << " | DEF: " << P->info.defense
         << " | Sp.ATK: " << P->info.spAtk << " | Sp.DEF: " << P->info.spDef
         << " | SPD: " << P->info.speed << "\n";
    cout << "Skill (" << P->skill.jumlah << "/" << MAX_SKILL << "):\n";
    printSkill(P->skill);
}

void createListTrainer(ListTrainer &L) {
    L.first = nullptr;
}

adrTrainer alokasiTrainer(InfoTrainer x) {
    adrTrainer P = new ElmTrainer;
    P->info = x;
    createListPokemon(P->pokemon);
    P->next = nullptr;
    return P;
}

void insertLastTrainer(ListTrainer &L, adrTrainer P) {
    if (P == nullptr) return;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrTrainer Q = L.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = P;
    }
}

adrTrainer findTrainer(ListTrainer L, string nama) {
    string target = kecil(nama);
    for (adrTrainer P = L.first; P != nullptr; P = P->next) {
        if (kecil(P->info.nama) == target) return P;
    }
    return nullptr;
}

void deleteTrainer(ListTrainer &L, adrTrainer P) {
    if (L.first == nullptr || P == nullptr) return;
    if (L.first == P) {
        L.first = P->next;
    } else {
        adrTrainer prev = L.first;
        while (prev->next != nullptr && prev->next != P) prev = prev->next;
        if (prev->next != P) return;
        prev->next = P->next;
    }
    clearListPokemon(P->pokemon);
    delete P;
}

void clearListTrainer(ListTrainer &L) {
    while (L.first != nullptr) {
        deleteTrainer(L, L.first);
    }
}

void printTrainer(ListTrainer L) {
    if (L.first == nullptr) {
        cout << "(Belum ada Trainer)\n";
        return;
    }
    int i = 1;
    for (adrTrainer P = L.first; P != nullptr; P = P->next, i++) {
        cout << i << ". " << P->info.nama
             << " (Badge: " << P->info.badge
             << ", Pokemon: " << P->pokemon.jumlah << "/" << MAX_POKEMON << ")\n";
    }
}

adrPokemon salinPokemon(adrPokemon asal) {
    if (asal == nullptr) return nullptr;
    adrPokemon baru = alokasiPokemon(asal->info);
    for (adrSkill S = asal->skill.first; S != nullptr; S = S->next) {
        insertLastSkill(baru->skill, alokasiSkill(S->info));
    }
    return baru;
}

void hapusPokemonMaster(ListPokemon &master, ListTrainer LT, adrPokemon P) {
    if (P == nullptr) return;
    string namaTarget = P->info.nama;
    for (adrTrainer T = LT.first; T != nullptr; T = T->next) {
        adrPokemon salinan = findPokemon(T->pokemon, namaTarget);
        while (salinan != nullptr) {
            deletePokemon(T->pokemon, salinan);
            salinan = findPokemon(T->pokemon, namaTarget);
        }
    }
    deletePokemon(master, P);
}

static bool elemenMenang(int a, int b) {
    return (a == AIR && b == API) ||
           (a == API && b == ANGIN) ||
           (a == ANGIN && b == TANAH) ||
           (a == TANAH && b == AIR);
}

double pengaliElemen(int penyerang, int target) {
    if (elemenMenang(penyerang, target)) return 1.25;
    if (elemenMenang(target, penyerang)) return 0.75;
    return 1.0;
}

int hitungDamage(adrPokemon penyerang, adrPokemon lawan, InfoSkill s, bool guard) {
    double statSerang = (s.kategori == FISIK) ? penyerang->info.attack : penyerang->info.spAtk;
    double statTahan = (s.kategori == FISIK) ? lawan->info.defense : lawan->info.spDef;
    if (statTahan < 1) statTahan = 1;

    double pengali = pengaliElemen(penyerang->info.elemen, lawan->info.elemen);
    double faktorGuard = guard ? 0.5 : 1.0;
    int damage = static_cast<int>(s.power * (statSerang / statTahan) * pengali * faktorGuard);
    return (damage < 1) ? 1 : damage;
}