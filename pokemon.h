#ifndef POKEMON_H
#define POKEMON_H

#include <string>
using namespace std;

const int MAX_POKEMON = 6;
const int MAX_SKILL = 4;

enum Elemen { API, AIR, TANAH, ANGIN };
enum Kategori { FISIK, SPESIAL };

const string NAMA_ELEMEN[] = {"Api", "Air", "Tanah", "Angin"};
const string NAMA_KATEGORI[] = {"Fisik", "Spesial"};

struct InfoTrainer {
    string nama;
    int badge;
};

struct InfoPokemon {
    string nama;
    int elemen, level, hp, attack, defense, spAtk, spDef, speed;
};

struct InfoSkill {
    string nama;
    int kategori, power;
};

typedef struct ElmTrainer *adrTrainer;
typedef struct ElmPokemon *adrPokemon;
typedef struct ElmSkill *adrSkill;

struct ElmSkill {
    InfoSkill info;
    adrSkill next;
};

struct ListSkill {
    adrSkill first;
    int jumlah;
};

struct ElmPokemon {
    InfoPokemon info;
    int sisaHp;
    ListSkill skill;
    adrPokemon next;
};

struct ListPokemon {
    adrPokemon first;
    int jumlah;
};

struct ElmTrainer {
    InfoTrainer info;
    ListPokemon pokemon;
    adrTrainer next;
};

struct ListTrainer {
    adrTrainer first;
};

string kecil(string s);

void createListSkill(ListSkill &L);
adrSkill alokasiSkill(InfoSkill x);
void insertLastSkill(ListSkill &L, adrSkill P);
adrSkill findSkill(ListSkill L, string nama);
void deleteSkill(ListSkill &L, adrSkill P);
void clearListSkill(ListSkill &L);
void printSkill(ListSkill L);

void createListPokemon(ListPokemon &L);
adrPokemon alokasiPokemon(InfoPokemon x);
void insertLastPokemon(ListPokemon &L, adrPokemon P);
adrPokemon findPokemon(ListPokemon L, string nama);
void deletePokemon(ListPokemon &L, adrPokemon P);
void clearListPokemon(ListPokemon &L);
void printPokemon(ListPokemon L);
void printDetail(adrPokemon P);

void createListTrainer(ListTrainer &L);
adrTrainer alokasiTrainer(InfoTrainer x);
void insertLastTrainer(ListTrainer &L, adrTrainer P);
adrTrainer findTrainer(ListTrainer L, string nama);
void deleteTrainer(ListTrainer &L, adrTrainer P);
void clearListTrainer(ListTrainer &L);
void printTrainer(ListTrainer L);

adrPokemon salinPokemon(adrPokemon asal);
void hapusPokemonMaster(ListPokemon &master, ListTrainer LT, adrPokemon P);

double pengaliElemen(int penyerang, int target);
int hitungDamage(adrPokemon penyerang, adrPokemon lawan, InfoSkill s, bool guard);

#endif