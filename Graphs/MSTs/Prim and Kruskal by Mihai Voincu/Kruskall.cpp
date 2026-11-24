#include "Kruskall.h"
#include "graph.h" //--core--

void kruskal(int &n, int &m, int L[N], graph *G)
{
	int i, j, k = 0, ct = 0; 
	int x, y;
	// k = edges in MST 
	// i = iterator pt parcurgerea muchiilor sortate	
	// ct = running sum -> outputl ( costul MST-ului ) 
	// L[x] = y  Nodul x e in grupa y

	n = G->noOfVertices;
	m = G->noOfEdges;

	//sortarea muchiilor
	for (i = 0; i < m; i++)

		for (j = i + 1; j < m; j++)

			if (G->pEdge[i].weight > G->pEdge[j].weight)
			{

				edge aux;

				aux = G->pEdge[i];
				G->pEdge[i] = G->pEdge[j];
				G->pEdge[j] = aux;
			}
	//-------------------------------------Kruskall------------------------------------
	for (int v = 0; v <= n; v++) // Initial fiecare nod e o componenta proprie

		L[v] = v;

	i = 0;

	printf("\n MST has the following edges: \n");

	while (k < n - 1 && i < m) // n-1 ar fi maximul de muchii posibil sau ramanem fara muchii
	{ //

		if (L[G->pEdge[i].source] != L[G->pEdge[i].destination]) 
		{ // Daca sursa si destinatie sunt in componenete diferite

			k++;

			ct = ct + G->pEdge[i].weight;

			printf("[%d <-> %d]\n", G->pEdge[i].source, G->pEdge[i].destination);

			x = L[G->pEdge[i].destination]; // unite the MSTs through edge [x,y]
			y = L[G->pEdge[i].source];

			for (int comp = 0; comp <= n; comp++)

				if (L[comp] == x)

					L[comp] = y;
		}

		i++;
	}

	if (k < n - 1)
	{
		printf("\n Warning: Graph is disconnected! Only %d edges found for MST.\n", k);
	}

	printf("\n Total cost = %d \n", ct);
	//--------------------------------------------------End------------------------------------------------
}
