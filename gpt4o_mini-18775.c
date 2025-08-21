//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

typedef struct {
    int vertices[MAX_VERTICES];
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize the graph
void initializeGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        g->vertices[i] = 0;
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

// Function to add a vertex to the graph
void addVertex(Graph* g, int vertex) {
    if (g->numVertices < MAX_VERTICES) {
        g->vertices[g->numVertices++] = vertex;
        printf("Added vertex: %d\n", vertex);
    } else {
        printf("Maximum number of vertices reached.\n");
    }
}

// Function to add an edge to the graph
void addEdge(Graph* g, int startVertex, int endVertex) {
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
        g->adjacencyMatrix[startIndex][endIndex] = 1;
        g->adjacencyMatrix[endIndex][startIndex] = 1; // Undirected graph
        printf("Added edge between %d and %d\n", startVertex, endVertex);
    } else {
        printf("One or both vertices not found.\n");
    }
}

// Function to print the adjacency matrix
void printAdjacencyMatrix(Graph* g) {
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d ", g->adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// Depth First Search (DFS) utility function
void DFSUtil(Graph* g, int vertexIndex, int visited[]) {
    visited[vertexIndex] = 1;
    printf("%d ", g->vertices[vertexIndex]);

    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjacencyMatrix[vertexIndex][i] == 1 && !visited[i]) {
            DFSUtil(g, i, visited);
        }
    }
}

// Function to perform DFS traversal
void depthFirstSearch(Graph* g) {
    int visited[MAX_VERTICES] = {0};
    printf("DFS traversal starting from vertex %d:\n", g->vertices[0]);
    DFSUtil(g, 0, visited);
    printf("\n");
}

// BFS utility function
void BFSUtil(Graph* g, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES], front = 0, rear = -1;

    visited[startVertex] = 1;
    queue[++rear] = startVertex;
    printf("BFS traversal starting from vertex %d:\n", g->vertices[startVertex]);

    while (front <= rear) {
        int currentIndex = queue[front++];
        printf("%d ", g->vertices[currentIndex]);

        for (int i = 0; i < g->numVertices; i++) {
            if (g->adjacencyMatrix[currentIndex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
    printf("\n");
}

// Function to perform BFS traversal
void breadthFirstSearch(Graph* g) {
    BFSUtil(g, 0);
}

int main() {
    Graph g;
    initializeGraph(&g);
    
    addVertex(&g, 1);
    addVertex(&g, 2);
    addVertex(&g, 3);
    addVertex(&g, 4);
    addVertex(&g, 5);

    addEdge(&g, 1, 2);
    addEdge(&g, 1, 3);
    addEdge(&g, 2, 4);
    addEdge(&g, 3, 5);
    addEdge(&g, 4, 5);
    
    printAdjacencyMatrix(&g);
    depthFirstSearch(&g);
    breadthFirstSearch(&g);

    return 0;
}