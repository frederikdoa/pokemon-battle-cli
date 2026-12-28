#include "pokemon.h"
#include <iostream>
#include <limits>
using namespace std;

int inputInt(const string &prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal && x <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Input tidak valid (" << minVal << "-" << maxVal << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string inputText(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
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

int main() {
    ListPokemon master;
    ListTrainer LT;
    createListPokemon(master);
    createListTrainer(LT);
    initSampleData(master, LT);

    cout << "Program Pokemon Battle CLI siap.\n";
    cout << "Compile dengan: g++ -std=c++17 main.cpp pokemon.cpp -o pokemon_battle\n";
    return 0;
}