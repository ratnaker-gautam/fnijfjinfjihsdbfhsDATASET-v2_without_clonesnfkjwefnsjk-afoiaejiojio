//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define E 13

int graph[V][V];
int parent[V];

void init_graph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v, int w) {
    graph[u][v] = w;
    graph[v][u] = w;
}

void kruskal_mst() {
    int i, j, u, v;
    int count = 0;
    int e = 0;

    for (i = 0; i < V; i++) {
        parent[i] = i;
    }

    for (i = 0; i < E; i++) {
        int u = rand() % V;
        int v = rand() % V;
        int w = rand() % 100 + 1;

        if (find_parent(u)!= find_parent(v)) {
            union_parent(u, v);
            graph[u][v] = w;
            graph[v][u] = w;
            count++;
        }
    }

    printf("The minimum spanning tree has %d edges\n", count);

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] > 0) {
                printf("%d - %d (%d)\n", i, j, graph[i][j]);
            }
        }
    }
}

int find_parent(int v) {
    if (parent[v]!= v) {
        parent[v] = find_parent(parent[v]);
    }
    return parent[v];
}

void union_parent(int u, int v) {
    int pu = find_parent(u);
    int pv = find_parent(v);

    if (pu!= pv) {
        parent[pv] = pu;
    }
}

int main() {
    srand(time(NULL));
    init_graph();

    add_edge(0, 1, 4);
    add_edge(0, 7, 8);
    add_edge(1, 2, 8);
    add_edge(1, 7, 11);
    add_edge(2, 3, 7);
    add_edge(2, 5, 4);
    add_edge(2, 8, 2);
    add_edge(3, 4, 9);
    add_edge(3, 5, 14);
    add_edge(4, 5, 10);
    add_edge(5, 6, 2);
    add_edge(6, 7, 1);
    add_edge(6, 8, 6);
    add_edge(7, 8, 7);

    kruskal_mst();

    return 0;
}