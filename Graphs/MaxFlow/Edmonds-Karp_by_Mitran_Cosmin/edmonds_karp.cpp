#include "edmonds_karp.h"

bool BFS(int rezidual[MAX_NODES][MAX_NODES], int n, int S, int T, int parent[])
{
	bool vizitat[MAX_NODES] = { false };
	int coada[MAX_NODES];
	int front = 0, rear = 0;

	coada[rear++] = S;
	vizitat[S] = true;
	parent[S] = -1;

	while (front < rear)
	{
		int u = coada[front++];

		for (int v = 0; v < n; v++)
		{
			// Exploram doar muchiile cu capacitate reziduala > 0
			if (!vizitat[v] && rezidual[u][v] > 0)
			{
				parent[v] = u;
				vizitat[v] = true;
				coada[rear++] = v;

				if (v == T)
					return true; // Am ajuns la destinatie
			}
		}
	}

	return false; // Nu mai exista drum de la S la T
}

int Edmonds_Karp(int capacitate[MAX_NODES][MAX_NODES], int n, int S, int T)
{
	int rezidual[MAX_NODES][MAX_NODES];
	int parent[MAX_NODES];

	// Initializare: graful rezidual este egal cu graful initial
	for (int u = 0; u < n; u++)
	{
		for (int v = 0; v < n; v++)
		{
			rezidual[u][v] = capacitate[u][v];
		}
	}

	int max_flow = 0;
	int pas = 1;

	// Cat timp BFS gaseste un drum P de la S la T in graful rezidual
	while (BFS(rezidual, n, S, T, parent))
	{
		// 1. Calculam bottleneck-ul b (minimul capacitatilor reziduale de pe drum)
		int b = INT_MAX;
		for (int v = T; v != S; v = parent[v])
		{
			int u = parent[v];
			if (rezidual[u][v] < b)
			{
				b = rezidual[u][v];
			}
		}

		// 2. Actualizam capacitatile reziduale (directe si inverse)
		for (int v = T; v != S; v = parent[v])
		{
			int u = parent[v];
			rezidual[u][v] -= b;
			rezidual[v][u] += b;
		}

		// 3. Adaugam b la fluxul total
		max_flow += b;

		// Afisare drum de augmentare (optional, pentru urmarirea pasilor)
		int drum[MAX_NODES], len = 0;
		for (int v = T; v != -1; v = parent[v])
			drum[len++] = v;

		printf("Pas %d | Drum: ", pas++);
		for (int i = len - 1; i >= 0; i--)
		{
			printf("%d%s", drum[i], (i > 0 ? " -> " : ""));
		}
		printf(" | Bottleneck: %d | Flux total: %d\n", b, max_flow);
	}

	return max_flow;
}