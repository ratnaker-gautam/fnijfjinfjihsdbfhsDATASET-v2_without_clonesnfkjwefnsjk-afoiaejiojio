//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct graph {
    int v;
    struct node **adjLists;
} graph;

graph *createGraph(int v) {
    graph *g = malloc(sizeof(graph));
    g->v = v;
    g->adjLists = malloc(v * sizeof(node *));
    for (int i = 0; i < v; i++) {
        g->adjLists[i] = NULL;
    }
    return g;
}

void addEdge(graph *g, int src, int dest) {
    node *n = malloc(sizeof(node));
    n->data = dest;
    n->next = g->adjLists[src];
    g->adjLists[src] = n;
}

void printGraph(graph *g) {
    for (int i = 0; i < g->v; i++) {
        node *t = g->adjLists[i];
        printf("%d: ", i);
        while (t) {
            printf("%d -> ", t->data);
            t = t->next;
        }
        printf("\n");
    }
}

void dfs(graph *g, int s) {
    int *visited = malloc(g->v * sizeof(int));
    for (int i = 0; i < g->v; i++) {
        visited[i] = 0;
    }
    dfs_r(g, s, visited);
}

void dfs_r(graph *g, int s, int *visited) {
    visited[s] = 1;
    printf("%d ", s);
    node *t = g->adjLists[s];
    while (t) {
        if (!visited[t->data]) {
            dfs_r(g, t->data, visited);
        }
        t = t->next;
    }
}

void bfs(graph *g, int s) {
    int *visited = malloc(g->v * sizeof(int));
    for (int i = 0; i < g->v; i++) {
        visited[i] = 0;
    }
    bfs_r(g, s, visited);
}

void bfs_r(graph *g, int s, int *visited) {
    int *q = malloc(g->v * sizeof(int));
    int f = 0, r = -1;
    q[++r] = s;
    visited[s] = 1;
    while (f <= r) {
        int v = q[f++];
        printf("%d ", v);
        node *t = g->adjLists[v];
        while (t) {
            if (!visited[t->data]) {
                q[++r] = t->data;
                visited[t->data] = 1;
            }
            t = t->next;
        }
    }
    free(q);
}

int main() {
    graph *g = createGraph(4);
    addEdge(g, 0, 1);
    addEdge(g, 0, 2);
    addEdge(g, 1, 2);
    addEdge(g, 2, 3);
    addEdge(g, 2, 0);
    addEdge(g, 3, 3);
    printGraph(g);
    printf("DFS: ");
    dfs(g, 2);
    printf("\nBFS: ");
    bfs(g, 2);
    printf("\n");
    return 0;
}