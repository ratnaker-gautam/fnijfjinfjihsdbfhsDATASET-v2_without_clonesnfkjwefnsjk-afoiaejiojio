//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
} Graph;

typedef struct {
    int start, end;
} Edge;

void initGraph(Graph *g) {
    g->vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

void addVertex(Graph *g, int vertex) {
    if (g->vertexCount < MAX_VERTICES) {
        g->vertices[g->vertexCount++] = vertex;
    } else {
        printf("Vertex limit reached. Cannot add vertex %d.\n", vertex);
    }
}

void addEdge(Graph *g, int start, int end) {
    if (start >= 0 && start < g->vertexCount && end >= 0 && end < g->vertexCount) {
        g->adjMatrix[start][end] = 1;
        g->adjMatrix[end][start] = 1; // For undirected graph
    } else {
        printf("Invalid vertices: %d and %d\n", start, end);
    }
}

void displayGraph(Graph *g) {
    printf("Graph representation using Adjacency Matrix:\n");
    for (int i = 0; i < g->vertexCount; i++) {
        for (int j = 0; j < g->vertexCount; j++) {
            printf("%d ", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void dfsHelper(Graph *g, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", g->vertices[vertex]);

    for (int i = 0; i < g->vertexCount; i++) {
        if (g->adjMatrix[vertex][i] == 1 && !visited[i]) {
            dfsHelper(g, i, visited);
        }
    }
}

void depthFirstSearch(Graph *g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    printf("Depth First Search starting from vertex %d:\n", g->vertices[startVertex]);
    dfsHelper(g, startVertex, visited);
    printf("\n");
}

void bfs(Graph *g, int startVertex) {
    int queue[MAX_VERTICES], front = -1, rear = -1;
    int visited[MAX_VERTICES] = {0};

    visited[startVertex] = 1;
    queue[++rear] = startVertex;

    printf("Breadth First Search starting from vertex %d:\n", g->vertices[startVertex]);

    while (front != rear) {
        front++;
        int currentVertex = queue[front];
        printf("%d ", g->vertices[currentVertex]);

        for (int i = 0; i < g->vertexCount; i++) {
            if (g->adjMatrix[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
    printf("\n");
}

int main() {
    Graph g;
    initGraph(&g);

    // Adding vertices
    addVertex(&g, 0);
    addVertex(&g, 1);
    addVertex(&g, 2);
    addVertex(&g, 3);
    addVertex(&g, 4);

    // Adding edges
    addEdge(&g, 0, 1);
    addEdge(&g, 0, 2);
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 4);

    // Display graph
    displayGraph(&g);

    // DFS traversal
    depthFirstSearch(&g, 0);

    // BFS traversal
    bfs(&g, 0);

    return 0;
}