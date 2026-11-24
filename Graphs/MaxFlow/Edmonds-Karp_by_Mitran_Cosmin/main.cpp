#include "edmonds_karp.h"
#include <iostream>

int main(int argc, char* argv[]) {
    std::string filename = "example.txt";
    if (argc > 1) {
        filename = argv[1];
    }

    std::cout << "=========================================================\n";
    std::cout << "       ALGORITMUL EDMONDS-KARP - FLUX MAXIM              \n";
    std::cout << "       Implementat in C++ (fara clase, folosind STL)     \n";
    std::cout << "       Autor: Mitran Cosmin                              \n";
    std::cout << "=========================================================\n";

    int n, source, sink;
    std::vector<std::vector<int>> capacity;
    std::vector<std::vector<int>> adj;
    std::vector<std::string> nodeNames;

    if (!loadGraph(filename, n, source, sink, capacity, adj, nodeNames)) {
        std::cerr << "Eroare la incarcarea fisierului: " << filename << "\n";
        return 1;
    }

    // 1. Afisare retea initiala
    printGraph(n, source, sink, capacity, nodeNames);

    // 2. Rulare Edmonds-Karp
    std::vector<std::vector<int>> flow;
    std::vector<std::vector<int>> residual;
    int maxFlow = edmondsKarp(n, source, sink, capacity, adj, flow, residual, nodeNames);

    // 3. Afisare rezultat detaliat pe fiecare muchie (flux / capacitate)
    printFlowResults(n, capacity, flow, maxFlow, nodeNames);

    // 4. Calcul si afisare Taietura Minima (Min-Cut)
    computeMinCut(n, source, capacity, residual, nodeNames);

    return 0;
}
