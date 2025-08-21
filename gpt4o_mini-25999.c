//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize the graph
void initGraph(Graph *g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->vertices[i] = 0;
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

// Function to add a vertex to the graph
void addVertex(Graph *g, int vertex) {
    if (g->numVertices < MAX_VERTICES) {
        g->vertices[g->numVertices++] = vertex;
    } else {
        printf("Graph is full, cannot add vertex %d\n", vertex);
    }
}

// Function to add an edge to the graph
void addEdge(Graph *g, int startVertex, int endVertex) {
    int startIndex = -1, endIndex = -1;

    for (int i = 0; i < g->numVertices; i++) {
        if (g->vertices[i] == startVertex) {
            startIndex = i;
        }
        if (g->vertices[i] == endVertex) {
            endIndex = i;
        }
    }

    if (startIndex != -1 && endIndex != -1) {
        g->adjMatrix[startIndex][endIndex] = 1;
        g->adjMatrix[endIndex][startIndex] = 1; // Assuming an undirected graph
    } else {
        printf("Error: One or both vertices not found.\n");
    }
}

// Function to print the adjacency matrix of the graph
void printGraph(Graph *g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

// Function to perform Depth-First Search (DFS)
void DFSUtil(Graph *g, int vertex, int visited[]) {
    visited[vertex] = 1;
    printf("%d ", g->vertices[vertex]);
    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjMatrix[vertex][i] == 1 && !visited[i]) {
            DFSUtil(g, i, visited);
        }
    }
}

// Function to initiate DFS traversal
void DFS(Graph *g) {
    int *visited = malloc(g->numVertices * sizeof(int));
    for (int i = 0; i < g->numVertices; i++) {
        visited[i] = 0;
    }
    printf("DFS Traversal:\n");
    for (int i = 0; i < g->numVertices; i++) {
        if (!visited[i]) {
            DFSUtil(g, i, visited);
        }
    }
    free(visited);
}

// Function to perform Breadth-First Search (BFS)
void BFS(Graph *g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[startVertex] = 1;
    queue[rear++] = startVertex;

    printf("BFS Traversal:\n");
    while (front < rear) {
        int currentVertex = queue[front++];
        printf("%d ", g->vertices[currentVertex]);

        for (int i = 0; i < g->numVertices; i++) {
            if (g->adjMatrix[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    Graph g;
    initGraph(&g);

    // Adding vertices
    addVertex(&g, 1);
    addVertex(&g, 2);
    addVertex(&g, 3);
    addVertex(&g, 4);
    addVertex(&g, 5);

    // Adding edges
    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 5);

    // Print the adjacency matrix
    printGraph(&g);

    // Perform DFS and BFS
    DFS(&g);
    printf("\n");
    BFS(&g, 0); // Start BFS from vertex 1 (index 0)

    return 0;
}