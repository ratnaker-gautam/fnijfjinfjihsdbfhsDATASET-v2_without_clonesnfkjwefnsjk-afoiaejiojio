//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    int from;
    int to;
    int weight;
} Edge;

typedef struct Graph {
    int numVertices;
    int numEdges;
    Edge *edges;
} Graph;

// Create a new graph with 'numVertices' vertices.
Graph *createGraph(int numVertices) {
    Graph *graph = (Graph *) malloc(sizeof(Graph));
    graph->numVertices = numVertices;
    graph->numEdges = 0;
    graph->edges = NULL;
    return graph;
}

// Add an edge to the graph.
void addEdge(Graph *graph, int from, int to, int weight) {
    graph->edges = (Edge *) realloc(graph->edges, (graph->numEdges + 1) * sizeof(Edge));
    graph->edges[graph->numEdges].from = from;
    graph->edges[graph->numEdges].to = to;
    graph->edges[graph->numEdges].weight = weight;
    graph->numEdges++;
}

// Print the graph.
void printGraph(Graph *graph) {
    for (int i = 0; i < graph->numEdges; i++) {
        printf("%d -> %d (weight: %d)\n", graph->edges[i].from, graph->edges[i].to, graph->edges[i].weight);
    }
}

// Depth-First Search (DFS) traversal of the graph.
void DFS(Graph *graph, int startVertex) {
    int *visited = (int *) calloc(graph->numVertices, sizeof(int));
    printf("DFS traversal: ");
    DFSUtil(graph, startVertex, visited);
    free(visited);
}

// Recursive helper function for DFS.
void DFSUtil(Graph *graph, int vertex, int *visited) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    for (int i = 0; i < graph->numEdges; i++) {
        if (graph->edges[i].from == vertex && !visited[graph->edges[i].to]) {
            DFSUtil(graph, graph->edges[i].to, visited);
        }
    }
}

// Breadth-First Search (BFS) traversal of the graph.
void BFS(Graph *graph, int startVertex) {
    int *visited = (int *) calloc(graph->numVertices, sizeof(int));
    int *queue = (int *) malloc(graph->numVertices * sizeof(int));
    int front = 0, rear = -1;
    printf("BFS traversal: ");
    BFSUtil(graph, startVertex, visited, queue, &front, &rear);
    free(visited);
    free(queue);
}

// Queue-based BFS helper function.
void BFSUtil(Graph *graph, int vertex, int *visited, int *queue, int *front, int *rear) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    enqueue(queue, rear, vertex);
    while (*front <= *rear) {
        int currentVertex = dequeue(queue, front);
        for (int i = 0; i < graph->numEdges; i++) {
            if (graph->edges[i].from == currentVertex && !visited[graph->edges[i].to]) {
                visited[graph->edges[i].to] = 1;
                printf("%d ", graph->edges[i].to);
                enqueue(queue, rear, graph->edges[i].to);
            }
        }
    }
}

// Queue enqueue operation.
void enqueue(int *queue, int *rear, int value) {
    (*rear)++;
    queue[*rear] = value;
}

// Queue dequeue operation.
int dequeue(int *queue, int *front) {
    int value = queue[*front];
    (*front)++;
    return value;
}

int main() {
    // Create a graph with 4 vertices.
    Graph *graph = createGraph(4);

    // Add edges to the graph.
    addEdge(graph, 0, 1, 2);
    addEdge(graph, 0, 2, 5);
    addEdge(graph, 1, 2, 4);
    addEdge(graph, 1, 3, 6);
    addEdge(graph, 2, 3, 3);

    // Print the graph.
    printGraph(graph);

    // Perform DFS traversal starting from vertex 0.
    DFS(graph, 0);
    printf("\n");

    // Perform BFS traversal starting from vertex 0.
    BFS(graph, 0);
    printf("\n");

    return 0;
}