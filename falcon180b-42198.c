//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <complex.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000
#define INF 0x3f3f3f3f

typedef struct {
    int id;
    int degree;
    int *adj;
} GraphNode;

GraphNode *createGraph(int n) {
    GraphNode *graph = calloc(n, sizeof(GraphNode));
    for (int i = 0; i < n; i++) {
        graph[i].id = i;
        graph[i].degree = 0;
        graph[i].adj = NULL;
    }
    return graph;
}

void addEdge(GraphNode *graph, int u, int v) {
    graph[u].adj = realloc(graph[u].adj, sizeof(int) * ++graph[u].degree);
    graph[u].adj[graph[u].degree - 1] = v;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    GraphNode *graph = createGraph(n);

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(graph, u, v);
    }

    return 0;
}