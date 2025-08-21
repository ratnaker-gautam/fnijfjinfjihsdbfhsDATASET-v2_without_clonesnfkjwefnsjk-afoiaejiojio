//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define V 9

// Number of vertices in the graph

int graph[V][V];

// The graph represented as an adjacency matrix

// A utility function to add an edge to the graph

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

// A recursive function used by topologicalSort

void topologicalSortUtil(int v, int visited[], int stack[]) {
    int i;
    visited[v] = 1;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            topologicalSortUtil(i, visited, stack);
        }
    }
    stack[0] = v;
}

// The function to do topological sort of the complete graph

void topologicalSort() {
    int visited[V];
    int stack[V];
    int i;

    // Mark all the vertices as not visited
    for (i = 0; i < V; i++)
        visited[i] = 0;

    // Call the recursive function to store topological
    // sort starting from all vertices one by one
    for (i = 0; i < V; i++) {
        if (visited[i] == 0)
            topologicalSortUtil(i, visited, stack);
    }

    // Print the vertices in breadth first manner
    printf("Following is Breadth First Traversal (starting from vertex 0)\n");
    for (i = 0; i < V; i++)
        printf("%d ", stack[i]);
}

// Driver program to test above functions

int main() {
    int i, j;

    // Add edges to the graph
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(2, 3);
    addEdge(3, 3);

    // Perform topological sort
    topologicalSort();

    return 0;
}