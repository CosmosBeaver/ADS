#include "Prim.h"
#include "Kruskall.h"
#include "graph.h"

int main(){
//-----------------------------------------Loading and Printing the Graph------------------------------
	graph *G;

	FILE* f = fopen("cost.txt", "r");
	if (f == NULL) {
		printf("Error: Could not open cost.txt\n");
		system("pause");
		return 1;
	}
	G = loadGraph(f);
	if (G == NULL) {
		printf("Error: Failed to load graph.\n");
		system("pause");
		return 1;
	}

	printf("\n Edges and Costs: \n");

	for(int i = 0; i < G->noOfEdges; i++){
		printf("[%d <-> %d] --- cost = %d \n", G->pEdge[i].source, G->pEdge[i].destination, G->pEdge[i].weight);
	}
//------------------------------------------------END---------------------------------------------------
//-----------------------------------------------PRIM---------------------------------------------------
	// Data for Prim's Algorithm:
	// V: Cost/weight adjacency matrix
	// Q: Nearest-in-tree vertex for each remaining vertex (priority queue)
	// H: MST edges / predecessor array (edge [H[i] <-> i])
	// n: Number of vertices
	// r: Root / start vertex
	// k: Total MST cost returned by prim()
	int V[N][N], Q[N], H[N], n = 0, r = 0, k = 0;

	k = prim(V, Q, H, n, r, G);

	printf("\n Prim: \n");

	displayMST(H, n);

	printf("\n MST cost = %d \n", k);
//-----------------------------------------------END------------------------------------------------------
//---------------------------------------------Kruskall---------------------------------------------------

	printf("\n Kruskall: \n");

	// Data for Kruskal's Algorithm:
	// m: Total number of edges in the graph
	// L: Component label array (Disjoint Sets / Union-Find) where L[i] is the component ID of vertex i
	int m = G->noOfEdges, L[N];

	kruskal(n, m, L, G);
//-----------------------------------------------END-----------------------------------------------------
	if (G != NULL) {
		if (G->pEdge != NULL) {
			free(G->pEdge);
		}
		free(G);
	}

	system("pause");
	return 0;
}
