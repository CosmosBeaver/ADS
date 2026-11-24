#ifndef EDMONDS_KARP_H
#define EDMONDS_KARP_H

#include <vector>
#include <string>

// Citeste reteaua de flux dintr-un fisier text.
// Format fisier:
// N M                (numar noduri, numar muchii)
// S T                (nodul sursa, nodul destinatie)
// u v capacitate     (pe M linii: muchii orientate cu capacitati)
// [etichete noduri]  (optional: N string-uri reprezentand numele nodurilor)
bool loadGraph(const std::string& filename,
               int& n,
               int& source,
               int& sink,
               std::vector<std::vector<int>>& capacity,
               std::vector<std::vector<int>>& adj,
               std::vector<std::string>& nodeNames);

// Afiseaza graful initial si detaliile retelei
void printGraph(int n,
                int source,
                int sink,
                const std::vector<std::vector<int>>& capacity,
                const std::vector<std::string>& nodeNames);

// Cautare in latime (BFS) pentru a gasi cel mai scurt drum de la S la T
// in graful rezidual (drum de augmentare cu cele mai putine muchii).
bool bfs(int n,
         int source,
         int sink,
         const std::vector<std::vector<int>>& residual,
         const std::vector<std::vector<int>>& adj,
         std::vector<int>& parent);

// Algoritmul Edmonds-Karp pentru determinarea fluxului maxim.
// Afiseaza pas cu pas: numarul iteratiei, drumul gasit, bottleneck-ul si fluxul acumulat.
int edmondsKarp(int n,
                int source,
                int sink,
                const std::vector<std::vector<int>>& capacity,
                const std::vector<std::vector<int>>& adj,
                std::vector<std::vector<int>>& flow,
                std::vector<std::vector<int>>& residual,
                const std::vector<std::string>& nodeNames);

// Afiseaza fluxul final trimis pe fiecare muchie (flux / capacitate).
void printFlowResults(int n,
                      const std::vector<std::vector<int>>& capacity,
                      const std::vector<std::vector<int>>& flow,
                      int maxFlow,
                      const std::vector<std::string>& nodeNames);

// Determina taietura minima (Min-Cut) pe baza nodurilor accesibile in graful rezidual final.
void computeMinCut(int n,
                   int source,
                   const std::vector<std::vector<int>>& capacity,
                   const std::vector<std::vector<int>>& residual,
                   const std::vector<std::string>& nodeNames);

#endif // EDMONDS_KARP_H
