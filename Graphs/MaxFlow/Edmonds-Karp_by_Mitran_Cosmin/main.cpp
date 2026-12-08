#include "edmonds_karp.h"

int main()
{
	FILE* f = fopen("input.txt", "r");
	if (f == NULL)
	{
		printf("Eroare la deschiderea fisierului input.txt!\n");
		return 1;
	}

	int n = 0, m = 0, S = 0, T = 0;
	if (fscanf(f, "%d %d %d %d", &n, &m, &S, &T) != 4)
	{
		fclose(f);
		return 1;
	}

	int capacitate[MAX_NODES][MAX_NODES] = { 0 };

	for (int i = 0; i < m; i++)
	{
		int u = 0, v = 0, cap = 0;
		if (fscanf(f, "%d %d %d", &u, &v, &cap) == 3)
		{
			capacitate[u][v] += cap;
		}
	}

	fclose(f);

	int flux_maxim = Edmonds_Karp(capacitate, n, S, T);
	printf("\nFlux maxim = %d\n", flux_maxim);

	return 0;
}