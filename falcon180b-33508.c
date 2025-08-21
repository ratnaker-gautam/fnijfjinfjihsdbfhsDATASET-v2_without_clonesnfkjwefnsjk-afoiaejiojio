//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define V 5
#define E 10

// Create a graph of V vertices and E edges
int graph[V][V] = { { 0, 1, 0, 0, 0 },
                    { 1, 0, 1, 0, 0 },
                    { 0, 1, 0, 1, 0 },
                    { 0, 0, 1, 0, 1 },
                    { 0, 0, 0, 1, 0 } };

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

// Function to print the graph
void printGraph() {
    int i, j;
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (graph[i][j] == 1)
                printf(" %d ", j);
            else
                printf(" -1 ");
        }
        printf("\n");
    }
}

// Function to traverse the graph using DFS
void DFS(int v, int visited[]) {
    int i;
    visited[v] = 1;
    printf(" %d ", v);

    for (i = 0; i < V; i++) {
        if (graph[v][i] == 1 && visited[i] == 0)
            DFS(i, visited);
    }
}

// Function to traverse the graph using BFS
void BFS(int s, int visited[]) {
    int i, j, k;
    int queue[V];
    int front = -1, rear = -1;

    visited[s] = 1;
    printf(" %d ", s);

    for (i = 0; i < V; i++) {
        if (graph[s][i] == 1 && visited[i] == 0) {
            rear++;
            queue[rear] = i;
        }
    }

    front = 0;
    while (front <= rear) {
        s = queue[front++];
        for (i = 0; i < V; i++) {
            if (graph[s][i] == 1 && visited[i] == 0) {
                rear++;
                queue[rear] = i;
            }
        }
    }
}

// Main function to call all other functions
int main() {
    int i, j;
    int visited[V] = { 0 };
    printf("Graph representation:\n");
    printGraph();
    printf("\nDFS traversal starting from vertex 0:\n");
    DFS(0, visited);
    printf("\nBFS traversal starting from vertex 0:\n");
    BFS(0, visited);
    return 0;
}