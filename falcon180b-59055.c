//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100

typedef struct {
    int data;
    bool visited;
} Vertex;

void initialize(Vertex graph[MAX]) {
    int i;
    for (i = 0; i < MAX; i++) {
        graph[i].data = i;
        graph[i].visited = false;
    }
}

void printGraph(Vertex graph[MAX]) {
    int i;
    for (i = 0; i < MAX; i++) {
        printf("%d ", graph[i].data);
    }
    printf("\n");
}

void addEdge(Vertex graph[MAX], int v, int w) {
    graph[v].data = w;
    graph[w].data = v;
}

void dfs(Vertex graph[MAX], int start) {
    int i;
    printf("Depth first traversal starting from vertex %d:\n", start);
    graph[start].visited = true;
    printf("%d ", start);
    for (i = 0; i < MAX; i++) {
        if (graph[i].visited == false && graph[start].data == i) {
            dfs(graph, i);
        }
    }
}

int main() {
    Vertex graph[MAX];
    int i, j;

    initialize(graph);

    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 0);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 3);

    printf("Adjacency list representation of the graph:\n");
    printGraph(graph);

    dfs(graph, 2);

    return 0;
}