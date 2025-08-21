//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 
This program represents a Romeo and Juliet style story using a graph. 
Each character in the story is represented by a vertex in the graph, 
and each interaction between characters is represented by an edge between 
the corresponding vertices. The program includes functions for adding 
vertices and edges, as well as printing the graph and performing a 
depth-first search.
*/

#define MAX_VERTEX 100
#define MAX_EDGE 1000
#define MAX_STRING 100

typedef struct {
    char name[MAX_STRING];
    int index;
} Vertex;

typedef struct {
    int source;
    int destination;
} Edge;

Vertex vertices[MAX_VERTEX];
Edge edges[MAX_EDGE];
int numVertices = 0;
int numEdges = 0;

// Function to add a vertex to the graph
void addVertex(char* name) {
    if (numVertices >= MAX_VERTEX) {
        printf("Error: Maximum number of vertices reached.\n");
        return;
    }
    strcpy(vertices[numVertices].name, name);
    vertices[numVertices].index = numVertices;
    numVertices++;
}

// Function to add an edge to the graph
void addEdge(int source, int destination) {
    if (numEdges >= MAX_EDGE) {
        printf("Error: Maximum number of edges reached.\n");
        return;
    }
    edges[numEdges].source = source;
    edges[numEdges].destination = destination;
    numEdges++;
}

// Function to print the graph
void printGraph() {
    printf("Graph:\n");
    for (int i = 0; i < numVertices; i++) {
        printf("%s (%d)\n", vertices[i].name, i);
    }
    printf("\n");
    for (int i = 0; i < numEdges; i++) {
        printf("Edge %d: %d -> %d\n", i, edges[i].source, edges[i].destination);
    }
}

// Function to perform a depth-first search on the graph
void dfs(int start, int visited[]) {
    printf("Depth-first search starting at %s:\n", vertices[start].name);
    visited[start] = 1;
    printf("%s ", vertices[start].name);
    for (int i = 0; i < numEdges; i++) {
        if (edges[i].source == start &&!visited[edges[i].destination]) {
            dfs(edges[i].destination, visited);
        }
    }
}

// Main function
int main() {
    addVertex("Romeo");
    addVertex("Juliet");
    addVertex("Tybalt");
    addVertex("Capulet");
    addVertex("Montague");
    addEdge(0, 1);
    addEdge(0, 3);
    addEdge(0, 4);
    addEdge(1, 2);
    addEdge(2, 3);
    addEdge(2, 4);
    printGraph();
    int visited[MAX_VERTEX] = {0};
    dfs(0, visited);
    return 0;
}