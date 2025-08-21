//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    int x, y;
} Node;

typedef struct {
    int from, to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int n, m;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % 100;
        nodes[i].y = rand() % 100;
    }
}

void add_edge(int from, int to, int weight) {
    edges[m++] = (Edge) {.from = from,.to = to,.weight = weight };
}

void kruskal() {
    int parent[MAX_NODES];
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    int count = 0;
    for (int i = 0; i < m; i++) {
        int root1 = find_parent(parent, edges[i].from);
        int root2 = find_parent(parent, edges[i].to);

        if (root1!= root2) {
            parent[root1] = root2;
            count++;
        }
    }

    printf("Minimum Spanning Tree has %d edges\n", count);
}

int find_parent(int parent[], int v) {
    if (parent[v]!= v) {
        parent[v] = find_parent(parent, parent[v]);
    }
    return parent[v];
}

int main() {
    init();

    int x1, y1, x2, y2;
    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter the coordinates of node %d: ", i + 1);
        scanf("%d %d", &nodes[i].x, &nodes[i].y);
    }

    printf("Enter the number of edges: ");
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        printf("Enter the endpoints and weight of edge %d: ", i + 1);
        scanf("%d %d %d", &edges[i].from, &edges[i].to, &edges[i].weight);
    }

    kruskal();

    return 0;
}