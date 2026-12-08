#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_NODES 100

// Cauta cu BFS cel mai scurt drum de augmentare de la S la T in graful rezidual
bool BFS(int rezidual[MAX_NODES][MAX_NODES], int n, int S, int T, int parent[]);

// Calculeaza fluxul maxim folosind algoritmul Edmonds-Karp
int Edmonds_Karp(int capacitate[MAX_NODES][MAX_NODES], int n, int S, int T);