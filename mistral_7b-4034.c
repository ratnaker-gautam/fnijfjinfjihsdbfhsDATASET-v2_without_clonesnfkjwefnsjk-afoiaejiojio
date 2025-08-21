//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VERTICES 100
#define MIN_COLOR 0
#define MAX_COLOR 6

typedef struct Edge {
    int dest;
    struct Edge *next;
} Edge;

typedef struct Graph {
    int V;
    int **adj;
} Graph;

void add_edge(Graph *g, int u, int v) {
    if (g->adj[u] == NULL) {
        g->adj[u] = (int *)malloc(sizeof(int));
        g->adj[u][0] = v;
    } else {
        int i;
        for (i = 0; g->adj[u][i] != -1; i++) {
            if (g->adj[u][i] == v) return;
        }
        g->adj[u] = (int *)realloc(g->adj[u], sizeof(int) * (i + 2));
        g->adj[u][i + 1] = v;
    }
}

int is_safe(Graph *g, int v, int color) {
    int i;
    for (i = 0; i < g->V; i++) {
        if (g->adj[i] != NULL) {
            for (int j = 0; g->adj[i][j] != -1; j += 2) {
                if (g->adj[i][j] == v && g->adj[i][j + 1] == color) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int graph_coloring(Graph *g, int m) {
    int v, i, color;

    for (v = 0; v < g->V; v++) {
        if (g->adj[v] == NULL) {
            g->adj[v] = (int *)malloc(sizeof(int) * 2);
            g->adj[v][0] = -1;
            g->adj[v][1] = -1;
            g->adj[v][0] = m;
            g->adj[v][1] = m;
            m--;
            if (m <= 0) return g->V;
            continue;
        }

        for (color = MIN_COLOR; color <= MAX_COLOR; color++) {
            if (is_safe(g, v, color)) {
                g->adj[v][0] = color;
                break;
            }
        }

        if (color > MAX_COLOR) {
            printf("Graph with %d vertices cannot be 5-colored.\n", g->V);
            exit(1);
        }
    }

    return 0;
}

int main() {
    int V, E, i, u, v;

    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->V = V;
    g->adj = (int **)calloc(V, sizeof(int *));

    srand(time(NULL));

    printf("Enter %d edges:\n", E);
    for (i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        add_edge(g, u, v);
        add_edge(g, v, u);
    }

    int m = MAX_COLOR;
    int colored_vertices = graph_coloring(g, m);

    printf("Graph colored with %d colors.\n", m - colored_vertices);

    free(g->adj);
    free(g);

    return 0;
}