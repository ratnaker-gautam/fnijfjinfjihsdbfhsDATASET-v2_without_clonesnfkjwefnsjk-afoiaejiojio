//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10

typedef struct {
    int adj[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

void initGraph(Graph* graph, int vertices) {
    graph->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            graph->adj[i][j] = 0; // Initialize all edges to 0
        }
    }
}

void addEdge(Graph* graph, int startVertex, int endVertex) {
    graph->adj[startVertex][endVertex] = 1; // Creating a directed edge
    graph->adj[endVertex][startVertex] = 1; // Uncomment for undirected graphs
}

void displayGraph(Graph* graph) {
    printf("Graph adjacency matrix:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = 0; j < graph->numVertices; j++) {
            printf("%d ", graph->adj[i][j]);
        }
        printf("\n");
    }
}

void depthFirstSearch(Graph* graph, int vertex, int visited[]) {
    visited[vertex] = 1; // Mark the vertex as visited
    printf("%d ", vertex);

    for (int i = 0; i < graph->numVertices; i++) {
        if (graph->adj[vertex][i] == 1 && !visited[i]) {
            depthFirstSearch(graph, i, visited); // Recursive DFS
        }
    }
}

void bfs(Graph* graph, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;

    visited[startVertex] = 1;
    printf("BFS Traversal: %d ", startVertex);
    queue[rear++] = startVertex; // Enqueue the start vertex

    while (front < rear) {
        int currentVertex = queue[front++];
        
        for (int i = 0; i < graph->numVertices; i++) {
            if (graph->adj[currentVertex][i] == 1 && !visited[i]) {
                visited[i] = 1;
                printf("%d ", i); // Print the visited vertex
                queue[rear++] = i; // Enqueue the vertex
            }
        }
    }
}

int main() {
    Graph graph;
    initGraph(&graph, MAX_VERTICES);
    
    // Add some edges to the graph
    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 3);
    addEdge(&graph, 1, 4);
    addEdge(&graph, 2, 5);
    addEdge(&graph, 3, 6);
    addEdge(&graph, 4, 6);
    addEdge(&graph, 5, 7);
    addEdge(&graph, 6, 8);
    addEdge(&graph, 7, 9);

    displayGraph(&graph);
    
    int visited[MAX_VERTICES] = {0};
    printf("DFS Traversal: ");
    depthFirstSearch(&graph, 0, visited);
    printf("\n");

    printf("BFS Traversal: ");
    bfs(&graph, 0);
    printf("\n");

    return 0;
}