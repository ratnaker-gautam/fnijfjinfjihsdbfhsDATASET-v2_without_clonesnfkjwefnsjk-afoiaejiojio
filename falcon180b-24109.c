//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define V 5

// Number of vertices in the graph

int graph[V][V];

// The graph represented as an adjacency matrix

void addEdge(int v, int w) {
    graph[v][w] = 1;
    graph[w][v] = 1;
}

// Function to add an edge to the graph

void bfs(int s) {
    int visited[V];

    // Mark all the vertices as not visited
    for (int i = 0; i < V; i++)
        visited[i] = 0;

    // Create a queue for BFS
    int queue[V];
    int front = 0, rear = 0;

    // Enqueue vertex s and mark it as visited
    visited[s] = 1;
    queue[rear++] = s;

    // Do BFS starting from s
    while (front < rear) {
        s = queue[front++];

        // Traverse through all adjacent vertices of s
        for (int i = 0; i < V; i++)
            if (graph[s][i] == 1 &&!visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
    }
}

// Breadth-first search of the graph starting from vertex 0

int main() {
    int i, j, k;

    // Add edges to the graph
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(2, 3);
    addEdge(3, 3);

    // BFS starting from vertex 2
    bfs(2);

    return 0;
}