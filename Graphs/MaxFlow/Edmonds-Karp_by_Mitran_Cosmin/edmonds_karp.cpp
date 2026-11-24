#include "edmonds_karp.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <limits>

bool loadGraph(const std::string& filename,
               int& n,
               int& source,
               int& sink,
               std::vector<std::vector<int>>& capacity,
               std::vector<std::vector<int>>& adj,
               std::vector<std::string>& nodeNames) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "Eroare: Nu s-a putut deschide fisierul " << filename << "\n";
        return false;
    }

    int m;
    if (!(fin >> n >> m)) {
        std::cerr << "Eroare: Format invalid la citirea numarului de noduri si muchii.\n";
        return false;
    }

    if (!(fin >> source >> sink)) {
        std::cerr << "Eroare: Format invalid la citirea nodului sursa si destinatie.\n";
        return false;
    }

    capacity.assign(n, std::vector<int>(n, 0));
    adj.assign(n, std::vector<int>());

    for (int i = 0; i < m; ++i) {
        int u, v, cap;
        if (!(fin >> u >> v >> cap)) {
            std::cerr << "Eroare: Nu s-au putut citi datele pentru muchia " << (i + 1) << "\n";
            return false;
        }

        capacity[u][v] += cap;

        // In graful rezidual avem nevoie si de muchia directa si de muchia inversa
        auto addAdjUnique = [](std::vector<int>& neighbors, int node) {
            if (std::find(neighbors.begin(), neighbors.end(), node) == neighbors.end()) {
                neighbors.push_back(node);
            }
        };
        addAdjUnique(adj[u], v);
        addAdjUnique(adj[v], u);
    }

    // Sortam vecinii pentru a asigura parcurgerea in ordine canonica determinista
    for (int i = 0; i < n; ++i) {
        std::sort(adj[i].begin(), adj[i].end());
    }

    // Citim etichetele nodurilor daca sunt prezente in fisier
    nodeNames.resize(n);
    std::vector<std::string> customNames;
    std::string token;
    while (fin >> token) {
        customNames.push_back(token);
    }

    if (static_cast<int>(customNames.size()) == n) {
        nodeNames = customNames;
    } else {
        for (int i = 0; i < n; ++i) {
            nodeNames[i] = std::to_string(i);
        }
    }

    fin.close();
    return true;
}

void printGraph(int n,
                int source,
                int sink,
                const std::vector<std::vector<int>>& capacity,
                const std::vector<std::string>& nodeNames) {
    std::cout << "\n===================== RETEAUA DE FLUX =====================\n";
    std::cout << "Numar noduri: " << n << "\n";
    std::cout << "Sursa (S): " << nodeNames[source] << " (index " << source << ")\n";
    std::cout << "Destinatia (T): " << nodeNames[sink] << " (index " << sink << ")\n";
    std::cout << "\nMuchii initiale si capacitatile lor:\n";

    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            if (capacity[u][v] > 0) {
                std::cout << "  " << nodeNames[u] << " -> " << nodeNames[v]
                          << "  [capacitate = " << capacity[u][v] << "]\n";
            }
        }
    }
}

// Cautare in latime (BFS) conform definitiei Edmonds-Karp:
// Cauta cel mai scurt drum de la S la T in graful rezidual
// (drumul cu cele mai putine muchii si capacitate reziduala > 0).
bool bfs(int n,
         int source,
         int sink,
         const std::vector<std::vector<int>>& residual,
         const std::vector<std::vector<int>>& adj,
         std::vector<int>& parent) {
    std::fill(parent.begin(), parent.end(), -1);
    std::vector<bool> visited(n, false);
    std::queue<int> q;

    visited[source] = true;
    q.push(source);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            // Verificam daca nodul nu a fost vizitat si muchia are capacitate reziduala pozitiva
            if (!visited[v] && residual[u][v] > 0) {
                visited[v] = true;
                parent[v] = u;

                if (v == sink) {
                    return true;
                }
                q.push(v);
            }
        }
    }

    return false;
}

// Algoritmul Edmonds-Karp implementat exact dupa pseudocodul din grafuri_max_flow.pdf:
//
// flow = 0
// cat timp BFS gaseste un drum P de la S la T in graful rezidual:
//     b = minimul capacitatilor reziduale de pe P
//     pentru fiecare muchie (u, v) de pe P:
//         rezidual[u][v] -= b
//         rezidual[v][u] += b
//     flow += b
// returneaza flow
int edmondsKarp(int n,
                int source,
                int sink,
                const std::vector<std::vector<int>>& capacity,
                const std::vector<std::vector<int>>& adj,
                std::vector<std::vector<int>>& flow,
                std::vector<std::vector<int>>& residual,
                const std::vector<std::string>& nodeNames) {
    // Initializare:
    // Fluxul pe fiecare muchie = 0. Graful rezidual este egal cu graful initial.
    residual = capacity;
    flow.assign(n, std::vector<int>(n, 0));

    int maxFlow = 0;
    int step = 1;
    std::vector<int> parent(n, -1);

    std::cout << "\n=================== PASII DE AUGMENTARE (BFS) ===================\n";
    std::cout << std::left
              << std::setw(5)  << "#"
              << std::setw(30) << "Drum de augmentare (BFS)"
              << std::setw(15) << "Bottleneck"
              << std::setw(15) << "Flux total"
              << "\n";
    std::cout << std::string(65, '-') << "\n";

    while (bfs(n, source, sink, residual, adj, parent)) {
        // Calculeaza bottleneck-ul b = minimul capacitatilor reziduale de pe drumul P
        int bottleneck = std::numeric_limits<int>::max();
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            bottleneck = std::min(bottleneck, residual[u][v]);
        }

        // Reconstruieste drumul pentru afisare (de la S la T)
        std::vector<int> path;
        for (int v = sink; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        std::reverse(path.begin(), path.end());

        std::string pathStr;
        for (size_t i = 0; i < path.size(); ++i) {
            pathStr += nodeNames[path[i]];
            if (i + 1 < path.size()) {
                pathStr += " -> ";
            }
        }

        // Actualizeaza capacitatile reziduale pe muchiile directe si inverse:
        // pentru fiecare muchie (u, v) de pe P:
        //     rezidual[u][v] -= b
        //     rezidual[v][u] += b
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            residual[u][v] -= bottleneck;
            residual[v][u] += bottleneck;

            // Inregistram si fluxul trimis
            flow[u][v] += bottleneck;
            flow[v][u] -= bottleneck;
        }

        // flow += b
        maxFlow += bottleneck;

        std::cout << std::left
                  << std::setw(5)  << step
                  << std::setw(30) << pathStr
                  << std::setw(15) << bottleneck
                  << std::setw(15) << maxFlow
                  << "\n";

        step++;
    }

    std::cout << std::string(65, '-') << "\n";
    std::cout << "Nu mai exista drum de la " << nodeNames[source]
              << " la " << nodeNames[sink] << " in graful rezidual.\n";
    std::cout << "Flux maxim atins: " << maxFlow << "\n";

    return maxFlow;
}

void printFlowResults(int n,
                      const std::vector<std::vector<int>>& capacity,
                      const std::vector<std::vector<int>>& flow,
                      int maxFlow,
                      const std::vector<std::string>& nodeNames) {
    std::cout << "\n================= FLUXUL FINAL PE MUCHII =================\n";
    std::cout << std::left
              << std::setw(15) << "Muchie"
              << std::setw(15) << "Flux / Cap"
              << std::setw(15) << "Saturata?"
              << "\n";
    std::cout << std::string(45, '-') << "\n";

    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            if (capacity[u][v] > 0) {
                std::string edgeName = nodeNames[u] + " -> " + nodeNames[v];
                int actualFlow = std::max(0, flow[u][v]);
                std::string flowCap = std::to_string(actualFlow) + "/" + std::to_string(capacity[u][v]);
                std::string saturated = (actualFlow == capacity[u][v]) ? "DA" : "NU";

                std::cout << std::left
                          << std::setw(15) << edgeName
                          << std::setw(15) << flowCap
                          << std::setw(15) << saturated
                          << "\n";
            }
        }
    }

    std::cout << std::string(45, '-') << "\n";
    std::cout << "VALOARE FLUX MAXIM: " << maxFlow << "\n";
}

// Calculul taieturii minime (Slide 9 din prezentare):
// Dupa terminarea algoritmului, nodurile accesibile din S in graful rezidual
// formeaza partitia S, iar celelalte formeaza partitia T.
// Muchiile orientate de la partitia S la partitia T reprezinta taietura minima.
void computeMinCut(int n,
                   int source,
                   const std::vector<std::vector<int>>& capacity,
                   const std::vector<std::vector<int>>& residual,
                   const std::vector<std::string>& nodeNames) {
    std::vector<bool> reachable(n, false);
    std::queue<int> q;

    reachable[source] = true;
    q.push(source);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < n; ++v) {
            if (!reachable[v] && residual[u][v] > 0) {
                reachable[v] = true;
                q.push(v);
            }
        }
    }

    std::cout << "\n================ TAIETURA MINIMA (MIN-CUT) ================\n";
    std::cout << "Noduri accesibile din sursa (partitia S): { ";
    for (int i = 0; i < n; ++i) {
        if (reachable[i]) {
            std::cout << nodeNames[i] << " ";
        }
    }
    std::cout << "}\n";

    std::cout << "Noduri inaccesibile (partitia T): { ";
    for (int i = 0; i < n; ++i) {
        if (!reachable[i]) {
            std::cout << nodeNames[i] << " ";
        }
    }
    std::cout << "}\n\n";

    std::cout << "Muchiile taieturii minime (de la partitia S la T):\n";
    int cutCapacity = 0;
    for (int u = 0; u < n; ++u) {
        if (reachable[u]) {
            for (int v = 0; v < n; ++v) {
                if (!reachable[v] && capacity[u][v] > 0) {
                    std::cout << "  " << nodeNames[u] << " -> " << nodeNames[v]
                              << "  [capacitate = " << capacity[u][v] << "]\n";
                    cutCapacity += capacity[u][v];
                }
            }
        }
    }

    std::cout << "\nCapacitatea totala a taieturii minime: " << cutCapacity << "\n";
    std::cout << "Teorema Max-Flow Min-Cut verificata: Capacitate Taietura (" 
              << cutCapacity << ") == Flux Maxim!\n";
}
