//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 9

int graph[V][V];
int color[V];
int parent[V];
int visited[V];

void initialize(int start) {
    int i;

    for (i = 0; i < V; i++) {
        visited[i] = 0;
        color[i] = -1;
        parent[i] = -1;
    }

    color[start] = 0;
    visited[start] = 1;
}

int find_parent(int i) {
    if (parent[i] == -1)
        return i;
    else
        return find_parent(parent[i]);
}

void union_parent(int i, int j) {
    int p1 = find_parent(i);
    int p2 = find_parent(j);

    if (p1!= p2) {
        if (color[p1] > color[p2]) {
            parent[p1] = p2;
        } else {
            parent[p2] = p1;
        }
    }
}

int is_safe(int i, int j) {
    int p1 = find_parent(i);
    int p2 = find_parent(j);

    if (p1 == p2)
        return 0;
    else
        return 1;
}

void kruskal() {
    int i, j, w, u, v;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] &&!visited[i] &&!visited[j]) {
                w = rand() % 6 + 1;

                if (is_safe(i, j)) {
                    color[j] = color[i] + w;
                    union_parent(i, j);
                }
            }
        }
    }
}

void print_solution(int start) {
    int i;

    for (i = 0; i < V; i++) {
        printf("%d ", color[i]);
    }
}

int main() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = rand() % 2;
        }
    }

    initialize(0);
    kruskal();
    print_solution(0);

    return 0;
}