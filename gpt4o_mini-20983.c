//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int src, dest, weight;
} Edge;

typedef struct {
    int numVertices;
    int numEdges;
    Edge edges[MAX_EDGES];
} Graph;

void initGraph(Graph* g, int vertices) {
    g->numVertices = vertices;
    g->numEdges = 0;
}

void addEdge(Graph* g, int src, int dest, int weight) {
    if (g->numEdges < MAX_EDGES) {
        g->edges[g->numEdges].src = src;
        g->edges[g->numEdges].dest = dest;
        g->edges[g->numEdges].weight = weight;
        g->numEdges++;
    } else {
        printf("Edge limit reached, cannot add more edges.\n");
    }
}

void printGraph(const Graph* g) {
    printf("Graph representation:\n");
    for (int i = 0; i < g->numEdges; i++) {
        printf("%d --(%d)--> %d\n", g->edges[i].src, g->edges[i].weight, g->edges[i].dest);
    }
}

void dfsUtil(const Graph* g, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    
    for (int i = 0; i < g->numEdges; i++) {
        if (g->edges[i].src == vertex && !visited[g->edges[i].dest]) {
            dfsUtil(g, g->edges[i].dest, visited);
        }
    }
}

void dfs(const Graph* g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    printf("DFS starting from vertex %d:\n", startVertex);
    dfsUtil(g, startVertex, visited);
    printf("\n");
}

void bfs(const Graph* g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[startVertex] = 1;
    queue[rear++] = startVertex;

    printf("BFS starting from vertex %d:\n", startVertex);
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (int i = 0; i < g->numEdges; i++) {
            if (g->edges[i].src == current && !visited[g->edges[i].dest]) {
                visited[g->edges[i].dest] = 1;
                queue[rear++] = g->edges[i].dest;
            }
        }
    }
    printf("\n");
}

int main() {
    Graph g;
    initGraph(&g, 6);
    
    addEdge(&g, 0, 1, 4);
    addEdge(&g, 0, 2, 2);
    addEdge(&g, 1, 2, 5);
    addEdge(&g, 1, 3, 10);
    addEdge(&g, 2, 3, 3);
    addEdge(&g, 3, 4, 7);
    addEdge(&g, 4, 5, 1);
    addEdge(&g, 3, 5, 8);
    
    printGraph(&g);

    dfs(&g, 0);
    bfs(&g, 0);

    return 0;
}