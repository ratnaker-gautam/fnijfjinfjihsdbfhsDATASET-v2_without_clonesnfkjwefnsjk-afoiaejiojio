//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define MAX_VERTICES 100
#define EDGE_WEIGHT_SIZE 10
typedef struct Edge {
    int dest;
    int weight[EDGE_WEIGHT_SIZE];
    struct Edge *next;
} Edge;
typedef struct Vertex {
    char name[20];
    Edge *adjList;
} Vertex;
Vertex graph[MAX_VERTICES];
int numVertices = 0;
void addEdge(int src, int dest, int weight) {
    Edge *newEdge = (Edge *) malloc(sizeof(Edge));
    newEdge->dest = dest;
    newEdge->next = graph[src].adjList;
    graph[src].adjList = newEdge;
    if (weight > 0) {
        newEdge->weight[0] = weight;
    }
}
void printGraph() {
    printf("Printing the adjacency list representation of the graph:\n");
    for (int i = 0; i < numVertices; i++) {
        printf("%s: ", graph[i].name);
        Edge *currentEdge = graph[i].adjList;
        while (currentEdge != NULL) {
            int dest = currentEdge->dest;
            int weight = currentEdge->weight[0];
            printf("(%s, %d, %d) ", graph[dest].name, dest, weight);
            currentEdge = currentEdge->next;
        }
        printf("\n");
    }
}
int main() {
    strcpy(graph[0].name, "Apple");
    strcpy(graph[1].name, "Banana");
    strcpy(graph[2].name, "Cherry");
    strcpy(graph[3].name, "Durian");
    strcpy(graph[4].name, "Elusive Fruit");
    addEdge(0, 1, 3);
    addEdge(0, 2, 1);
    addEdge(1, 3, 2);
    addEdge(2, 0, 1);
    addEdge(2, 3, 5);
    addEdge(3, 4, 7);
    addEdge(4, 3, 2);
    numVertices = 5;
    printGraph();
    return 0;
}