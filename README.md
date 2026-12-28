# Pokemon Battle CLI

Simulasi pertarungan Pokemon berbasis teks (CLI) yang dibuat menggunakan bahasa C++.

Program ini menyimpan data trainer, Pokemon, dan skill dalam multi linked list tiga tingkat. Pengguna dapat mengelola data trainer dan Pokemon, lalu menjalankan pertarungan antar dua trainer dengan sistem elemen, skill fisik/spesial, guard, dan kecepatan.

## Fitur
- Multi linked list: Trainer → Pokemon → Skill
- Maksimal 6 Pokemon per trainer dan 4 skill per Pokemon
- Sistem elemen (Api, Air, Tanah, Angin) dengan pengali kelemahan
- Battle turn-based dengan opsi serang, guard, atau ganti Pokemon
- Validasi input dan pembersihan memori otomatis
- Data contoh (Ash dan Gary) dimuat otomatis saat program dijalankan

## Cara Compile dan Menjalankan
```bash
g++ -std=c++17 main.cpp pokemon.cpp -o pokemon_battle
./pokemon_battle
```

## Struktur File
- `pokemon.h` — Deklarasi struktur data dan fungsi
- `pokemon.cpp` — Implementasi linked list dan perhitungan damage
- `main.cpp` — Menu utama dan logika battle
