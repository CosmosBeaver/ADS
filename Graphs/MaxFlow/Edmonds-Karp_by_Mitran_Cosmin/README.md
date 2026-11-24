# Algoritmul Edmonds-Karp - Determinarea Fluxului Maxim

**Autor:** Mitran Cosmin  
**Disciplina:** ADS / Structuri de Date si Algoritmi  
**Ghidat dupa:** `grafuri_max_flow.pdf`

---

## 1. Descrierea implementarii

Implementarea este realizata in **C++ fara clase**, adoptand un stil procedural si utilizand containerele si algoritmii din **STL** (`std::vector`, `std::queue`, `std::min`, `std::sort`, `std::string`, `std::ifstream`, `std::iostream`, `std::iomanip`) pentru a pune accentul pe logica algoritmica si claritate:

- **Logica reziduala:** Matrice de adiacenta si capacitati reziduale `residual[u][v]`.
- **Selectia drumului:** Parcurgere in latime (BFS) pe graful rezidual pentru a gasi drumul de augmentare cu numar minim de muchii ($O(V \cdot E^2)$).
- **Bottleneck:** Calculat ca minimul capacitatilor reziduale de-a lungul drumului gasit de BFS.
- **Actualizare flux:** Actualizarea capacitatilor reziduale pe muchiile directe (`-= bottleneck`) si inverse (`+= bottleneck`).
- **Taietura minima (Min-Cut):** Dupa terminarea algoritmului, partitia $S$ contine nodurile accesibile din sursa in graful rezidual final, iar partitia $T$ restul nodurilor. Muchiile de la $S$ la $T$ formeaza taietura minima a carei capacitate este egala cu fluxul maxim.

---

## 2. Structura fisierelor

- [`edmonds_karp.h`](file:///c:/Users/colco/Documents/info/SDA/ADS/Graphs/MaxFlow/by_Mitran_Cosmin/edmonds_karp.h) — Declaratiile functiilor si prototipurilor.
- [`edmonds_karp.cpp`](file:///c:/Users/colco/Documents/info/SDA/ADS/Graphs/MaxFlow/by_Mitran_Cosmin/edmonds_karp.cpp) — Implementarea functiilor (`loadGraph`, `bfs`, `edmondsKarp`, `printFlowResults`, `computeMinCut`).
- [`main.cpp`](file:///c:/Users/colco/Documents/info/SDA/ADS/Graphs/MaxFlow/by_Mitran_Cosmin/main.cpp) — Functia principala: citeste graful, executa algoritmul si afiseaza rezultatele detaliate.
- [`example.txt`](file:///c:/Users/colco/Documents/info/SDA/ADS/Graphs/MaxFlow/by_Mitran_Cosmin/example.txt) — Graful din prezentarea `grafuri_max_flow.pdf` (Slide 7 & 8).
- `grafuri_max_flow.pdf` — Prezentarea suport.

---

## 3. Formatul fisierului `example.txt`

```text
6 9
0 5
0 1 10
0 2 10
1 2 2
1 3 4
1 4 8
2 4 9
4 3 6
3 5 10
4 5 10
S A B C D T
```

- Linia 1: `N M` (numar noduri, numar muchii)
- Linia 2: `S T` (indexul sursei, indexul destinatiei)
- Urmatoarele `M` linii: `u v capacitate` (muchie orientata de la `u` la `v`)
- Linia finala (optionala): etichetele nodurilor (`S`, `A`, `B`, `C`, `D`, `T`).

---

## 4. Compilare si Rulare

```bash
g++ -std=c++11 -Wall -O2 main.cpp edmonds_karp.cpp -o edmonds_karp.exe
./edmonds_karp.exe example.txt
```
