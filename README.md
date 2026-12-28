# Pokemon Battle CLI

Simulasi pertarungan Pokemon berbasis teks (CLI) yang dibuat menggunakan bahasa C++.

Program ini menyimpan data trainer, Pokemon, dan skill dalam multi linked list tiga tingkat. Pengguna dapat mengelola data trainer dan Pokemon, lalu menjalankan pertarungan antar dua trainer dengan sistem elemen, skill fisik/spesial, guard, dan kecepatan.

## Fitur
- Multi linked list: Trainer → Pokemon → Skill
- Maksimal 6 Pokemon per trainer dan 4 skill per Pokemon
- Sistem elemen (Api, Air, Tanah, Angin) dengan pengali kelemahan
- Battle turn-based dengan opsi serang, guard, atau ganti Pokemon
- Data contoh (Ash dan Gary) dimuat otomatis saat program dijalankan

## Stat Pokemon
Setiap Pokemon memiliki 6 stat:
- **HP** — Nyawa
- **Attack** — Digunakan untuk skill Fisik
- **Defense** — Pertahanan dari skill Fisik
- **Sp. Atk** — Digunakan untuk skill Spesial
- **Sp. Def** — Pertahanan dari skill Spesial
- **Speed** — Menentukan siapa yang menyerang lebih dulu

Tidak ada sistem critical hit.

## Sistem Elemen
Ada 4 elemen: **Api**, **Air**, **Tanah**, dan **Angin**.

![Siklus Elemen](element_cycle.jpg)

Arah panah menunjukkan kelemahan. Contohnya Air lemah terhadap Api, sehingga damage yang diberikan Air ke Api menjadi ×1.25. Sebaliknya, Api kuat terhadap Air, sehingga damage yang diberikan Api ke Air menjadi ×0.75.

Jika elemen penyerang dan target sama, atau tidak saling lemah (contohnya Angin lawan Air), maka damage tetap normal (×1.0).

## Perhitungan Damage
```
damage = power × (stat serang / stat bertahan) × pengali elemen × pengali guard
```
- Skill Fisik memakai Attack vs Defense
- Skill Spesial memakai Sp. Atk vs Sp. Def
- Guard mengurangi damage yang diterima menjadi ×0.5
- Hasil minimal 1

## Struktur File
- `pokemon.h` — Deklarasi struktur data dan fungsi
- `pokemon.cpp` — Implementasi linked list dan perhitungan damage
- `main.cpp` — Menu utama dan logika battle
