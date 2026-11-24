#ifndef _PRIM_H_
#define _PRIM_H_

#include <stdio.h>
#include <iostream>
#include "graph.h"  //--core--

#define VMAX 1000000

/*
	Semnificatia variabilelor pentru algoritmul lui Prim:
	- a: matricea de adiacenta cu costurile muchiilor (a[i][j] = costul muchiei sau VMAX daca nu exista muchie)
	- Q: vectorul ce retine pentru fiecare nod i nevizitat nodul din arbore cel mai apropiat de el (Q[i] = 0 daca i este in MST)
	- H: vectorul ce retine muchiile arborelui de acoperire minim (muchia [H[i] <-> i])
	- n: numarul de noduri din graf
	- r: nodul radacina / de pornire
	- k: numarul de muchii adaugate in MST (pana la n-1)
*/

int prim(int a[N][N], int Q[N], int H[N], int &n, int &r, graph *G);
void displayMST(int H[N], int n);

/* utils*/
void init(int a[N][N], int Q[N], int H[N], int n);
int findEdge(int a[N][N], int Q[N], int n);
void updateQ(int a[N][N], int Q[N], int n, int j);

#endif
