//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 100
#define MAX_EDGE 200

typedef struct {
    int vertex;
    int weight;
    struct edge *next;
} edge;

typedef struct {
    int vertex;
    int degree;
    struct vertex *next;
} vertex;

void addEdge(int u, int v, int w, vertex *graph) {
    edge *e = (edge *)malloc(sizeof(edge));
    e->vertex = v;
    e->weight = w;
    e->next = graph[u].next;
    graph[u].next = e;
}

void DFS(int v, int visited[], vertex *graph) {
    visited[v] = 1;
    printf("%d ", v);
    vertex *temp = graph[v].next;
    while (temp!= NULL) {
        if (visited[temp->vertex] == 0) {
            DFS(temp->vertex, visited, graph);
        }
        temp = temp->next;
    }
}

int main() {
    vertex graph[MAX_VERTEX];
    int i, j, k, u, v, w;
    printf("Enter the number of vertices: ");
    scanf("%d", &i);
    for (j = 0; j < i; j++) {
        printf("Enter the degree of vertex %d: ", j);
        scanf("%d", &k);
        graph[j].vertex = j;
        graph[j].degree = k;
        graph[j].next = NULL;
    }
    printf("Enter the edges with their weights: ");
    for (j = 0; j < i; j++) {
        scanf("%d %d %d", &u, &v, &w);
        addEdge(u, v, w, graph);
    }
    printf("Enter the starting vertex for DFS: ");
    scanf("%d", &u);
    int visited[i];
    memset(visited, 0, sizeof(visited));
    DFS(u, visited, graph);
    return 0;
}