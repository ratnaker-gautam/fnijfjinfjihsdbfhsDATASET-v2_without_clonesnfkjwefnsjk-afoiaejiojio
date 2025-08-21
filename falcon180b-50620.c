//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 100
#define MAX_EDGES 1000

// struct to represent a graph
struct Graph {
    int numVertices;
    char* vertexNames[MAX_VERTEX];
    int* adjacencyMatrix[MAX_VERTEX];
};

// function to initialize the graph
void initializeGraph(struct Graph* graph, int numVertices) {
    graph->numVertices = numVertices;
    for (int i = 0; i < numVertices; i++) {
        graph->vertexNames[i] = (char*)malloc(100 * sizeof(char));
        sprintf(graph->vertexNames[i], "V%d", i + 1);
        graph->adjacencyMatrix[i] = (int*)malloc(numVertices * sizeof(int));
        for (int j = 0; j < numVertices; j++) {
            graph->adjacencyMatrix[i][j] = 0;
        }
    }
}

// function to add an edge to the graph
void addEdge(struct Graph* graph, int source, int destination) {
    graph->adjacencyMatrix[source][destination] = 1;
    graph->adjacencyMatrix[destination][source] = 1;
}

// function to print the graph
void printGraph(struct Graph* graph) {
    printf("Number of vertices: %d\n", graph->numVertices);
    printf("Vertices:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        printf("V%d: %s\n", i + 1, graph->vertexNames[i]);
    }
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        for (int j = 0; j < graph->numVertices; j++) {
            if (graph->adjacencyMatrix[i][j] == 1) {
                printf("V%d -- V%d \\n", i + 1, j + 1);
            }
        }
    }
}

// main function to test the graph implementation
int main() {
    struct Graph graph;
    initializeGraph(&graph, 5);
    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 2);
    addEdge(&graph, 2, 3);
    addEdge(&graph, 3, 4);
    printGraph(&graph);
    return 0;
}