//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: scalable
/* This is a C program to represent a graph using adjacency matrix.
* The program takes input from the user for the number of vertices and edges.
* It then creates an adjacency matrix and performs DFS to traverse the graph.
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define V 100 // Maximum number of vertices

/* Function to add an edge between two vertices */
void addEdge(int graph[V][V], int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

/* Function to perform DFS on the graph */
void DFS(int graph[V][V], int visited[V], int v) {
    printf("%d ", v);
    visited[v] = 1;
    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] &&!visited[i])
            DFS(graph, visited, i);
    }
}

/* Function to read graph from user input */
void readGraph(int graph[V][V]) {
    int u, v;
    printf("Enter the number of edges: ");
    scanf("%d", &u);
    printf("Enter the edges:\n");
    while (u--) {
        scanf("%d %d", &v, &v);
        addEdge(graph, v, v);
    }
}

/* Function to print the graph */
void printGraph(int graph[V][V]) {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

/* Main function */
int main() {
    int graph[V][V], visited[V];
    int i, j;

    /* Initialize graph and visited arrays */
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }
    for (i = 0; i < V; i++) {
        visited[i] = 0;
    }

    /* Read graph from user input */
    readGraph(graph);

    /* Perform DFS on the graph */
    printf("DFS traversal starting from vertex 0:\n");
    DFS(graph, visited, 0);

    return 0;
}