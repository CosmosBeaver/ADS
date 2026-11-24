#ifndef _KRUSKALL_H_
#define _KRUSKALL_H_

#include <stdio.h>
#include <iostream>
#include "graph.h"		//--From Core--

/*
Semnificatia variabilelor pentru algoritmul lui Kruskal:
- n: numarul de varfuri
- m: numarul de muchii
- L: vectorul de componente conexe (Disjoint Sets); L[i] reprezinta identificatorul componentei din care face parte varful i
- G: structura grafului cu lista de muchii (source, destination, weight)
*/

void kruskal(int &n, int &m, int L[N], graph *G);

#endif



