//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Data structure to represent a graph
typedef struct Graph {
    int V;          // Number of vertices
    int E;          // Number of edges
    int **adj;      // Adjacency matrix
} Graph;

// Function to create a graph
Graph* createGraph(int V, int E) {
    Graph* graph = (Graph*) malloc(sizeof(Graph));
    graph->V = V;
    graph->E = E;
    graph->adj = (int**) malloc(V * sizeof(int*));
    for (int i = 0; i < V; i++) {
        graph->adj[i] = (int*) malloc(V * sizeof(int));
    }
    return graph;
}

// Function to add an edge to a graph
void addEdge(Graph* graph, int u, int v) {
    graph->adj[u][v] = 1;
    graph->adj[v][u] = 1;
}

// Function to print a graph
void printGraph(Graph* graph) {
    for (int i = 0; i < graph->V; i++) {
        for (int j = 0; j < graph->V; j++) {
            printf("%d ", graph->adj[i][j]);
        }
        printf("\n");
    }
}

// Function to perform DFS on a graph
void DFS(Graph* graph, int v) {
    int visited[graph->V];
    for (int i = 0; i < graph->V; i++) {
        visited[i] = 0;
    }
    DFS_visit(graph, v, visited);
}

// Recursive function to perform DFS on a graph
void DFS_visit(Graph* graph, int v, int* visited) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < graph->V; i++) {
        if (graph->adj[v][i] == 1 && visited[i] == 0) {
            DFS_visit(graph, i, visited);
        }
    }
}

// Function to perform BFS on a graph
void BFS(Graph* graph, int v) {
    int visited[graph->V];
    for (int i = 0; i < graph->V; i++) {
        visited[i] = 0;
    }
    BFS_visit(graph, v, visited);
}

// Recursive function to perform BFS on a graph
void BFS_visit(Graph* graph, int v, int* visited) {
    int queue[graph->V];
    int front = 0;
    int rear = 0;
    visited[v] = 1;
    queue[rear] = v;
    rear++;
    while (front != rear) {
        v = queue[front];
        front++;
        printf("%d ", v);
        for (int i = 0; i < graph->V; i++) {
            if (graph->adj[v][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[rear] = i;
                rear++;
            }
        }
    }
}

// Main function
int main() {
    // Create a graph
    Graph* graph = createGraph(5, 6);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 0, 3);
    addEdge(graph, 1, 2);
    addEdge(graph, 2, 3);
    addEdge(graph, 2, 4);

    // Print the graph
    printGraph(graph);

    // Perform DFS on the graph
    DFS(graph, 0);
    printf("\n");

    // Perform BFS on the graph
    BFS(graph, 0);
    printf("\n");

    return 0;
}