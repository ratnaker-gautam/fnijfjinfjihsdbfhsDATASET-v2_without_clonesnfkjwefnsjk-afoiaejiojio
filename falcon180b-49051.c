//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VERTS 1000

typedef struct {
    int x, y;
} vertex;

typedef struct {
    int start, end;
} edge;

vertex vertices[MAX_VERTS];
edge edges[MAX_VERTS];
int num_verts, num_edges;

void add_vertex(int x, int y) {
    vertices[num_verts].x = x;
    vertices[num_verts].y = y;
    num_verts++;
}

void add_edge(int start, int end) {
    edges[num_edges].start = start;
    edges[num_edges].end = end;
    num_edges++;
}

void kruskal() {
    int parent[MAX_VERTS];
    int rank[MAX_VERTS];
    int i, j, k;

    for (i = 0; i < num_verts; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    for (i = 0; i < num_edges; i++) {
        j = find_parent(parent, edges[i].start);
        k = find_parent(parent, edges[i].end);

        if (j!= k) {
            if (rank[j] > rank[k]) {
                parent[k] = j;
            } else {
                parent[j] = k;
                if (rank[j] == rank[k]) {
                    rank[k]++;
                }
            }
        }
    }

    for (i = 0; i < num_verts; i++) {
        for (j = 0; j < num_verts; j++) {
            if (i!= j && find_parent(parent, i) == find_parent(parent, j)) {
                printf("%d - %d\n", i, j);
            }
        }
    }
}

int find_parent(int parent[], int v) {
    if (parent[v]!= v) {
        parent[v] = find_parent(parent, parent[v]);
    }

    return parent[v];
}

int main() {
    int i, j;

    for (i = 0; i < 5; i++) {
        add_vertex(i * 100, i * 50);
    }

    for (i = 0; i < 4; i++) {
        add_edge(i, i + 1);
    }

    kruskal();

    return 0;
}