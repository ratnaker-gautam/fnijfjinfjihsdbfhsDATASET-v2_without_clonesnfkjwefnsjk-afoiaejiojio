//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define V 5
#define E 9

int graph[V][V]; // Adjacency matrix representation of the graph
char vertices[V][10] = {"A", "B", "C", "D", "E"}; // Names of the vertices

// Function to add an edge to the graph
void addEdge(int v, int w) {
    graph[v][w] = 1; // Mark the edge as present in the graph
    graph[w][v] = 1; // Since the graph is undirected, mark the edge in both directions
}

// Function to print the graph
void printGraph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                printf("%c -- %c\n", vertices[i][0], vertices[j][0]);
            }
        }
    }
}

// Function to perform depth-first search on the graph
void dfs(int v, bool visited[]) {
    visited[v] = true;
    printf("%c ", vertices[v][0]);

    int i;
    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 &&!visited[i]) {
            dfs(i, visited);
        }
    }
}

int main() {
    int i, j;

    // Initialize the graph with edges
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(2, 3);
    addEdge(3, 3);

    // Print the graph
    printf("Graph representation:\n");
    printGraph();

    // Perform depth-first search starting from vertex 2
    bool visited[V];
    for (i = 0; i < V; i++) {
        visited[i] = false;
    }
    dfs(2, visited);

    return 0;
}