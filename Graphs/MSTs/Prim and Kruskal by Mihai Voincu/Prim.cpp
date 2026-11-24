#include "Prim.h"
#include "graph.h" //--core--

/*
Semnificatia variabilelor pentru algoritmul lui Prim:
- a: matricea de costuri/ponderi (a[i][j] = cost sau VMAX daca nu exista muchie).
- Q: vectorul de legaturi optime catre arborele curent; pentru nodul i neadaugat, Q[i] este nodul din MST cel mai apropiat. Cand nodul este adaugat in MST, Q[i] = 0.
- H: vectorul tatilor / muchiilor din MST; retine muchia [H[i] <-> i].
- n: numarul de varfuri.
- r: varful de start (radacina).
- ct: costul total al arborelui minim de acoperire.
- k: contorul de muchii adaugate (pana la n - 1).
Nu se mai foloseste dimensiune fixa de 50; se foloseste constanta N (300) din graph.h.
*/

int findEdge(int a[N][N], int Q[N], int n)
{

	int i, j = 0, min = VMAX;

	for (i = 1; i <= n; i++)

		if (Q[i] != 0 && a[Q[i]][i] < min)
		{

			min = a[Q[i]][i];
			j = i;
		}

	return j;
}

void init(int a[N][N], int Q[N], int H[N], int n)
{

	for (int i = 0; i <= n; i++)
	{

		Q[i] = 0;
		H[i] = 0;

		for (int j = 0; j <= n; j++)

			a[i][j] = 0;
	}
}

void updateQ(int a[N][N], int Q[N], int n, int j)
{

	for (int i = 1; i <= n; i++)

		if (Q[i] != 0 && a[i][Q[i]] > a[i][j])

			Q[i] = j;
}

void displayMST(int H[N], int n)
{

	printf("\n MST has the following edges: \n");

	for (int i = 1; i <= n; i++)

		if (H[i] != 0)

			printf("[%d <-> %d] \n", H[i], i);
}

int prim(int a[N][N], int Q[N], int H[N], int &n, int &r, graph *G)
{

	//-----------------------------------------Loading--------------------------------------
	int k = 0, ct = 0;

	int x, y, c, i, j;

	n = G->noOfVertices;
	r = 1;

	init(a, Q, H, n);

	for (i = 1; i <= n; i++)
	{

		for (j = 1; j <= n; j++)
		{

			if (i != j)
			{

				a[i][j] = VMAX;
			}
		}
	}

	for (i = 0; i < G->noOfEdges; i++)
	{

		x = G->pEdge[i].source;
		y = G->pEdge[i].destination;
		c = G->pEdge[i].weight;

		if (x <= n && y <= n && x != y && c < a[x][y])
		{
			a[x][y] = a[y][x] = c;
		}
	}

	for (i = 1; i <= n; i++)

		if (i != r)

			Q[i] = r;

	//----------------------------------------------EnD------------------------------------------------
	//---------------------------------------------Prim------------------------------------------------

	while (k < n - 1)
	{ // until there are still more edges

		j = findEdge(a, Q, n); // choose a minimum cost edge that does not form a cycle

		if (j == 0)
		{
			printf("\n Warning: Graph is disconnected! MST cannot span all vertices.\n");
			break;
		}

		H[j] = Q[j];
		ct += a[Q[j]][j]; // add the edge in the MST and its cost to the total cost

		Q[j] = 0;			 // delete the added node
		updateQ(a, Q, n, j); // update the priority queue

		k++;
	}

	return ct;
}
