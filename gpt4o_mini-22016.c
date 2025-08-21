//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20  
#define INF 99999

int graph[MAX][MAX];
int parent[MAX];
bool visited[MAX];
int distance[MAX];
int n;

void initializeSingleSource(int start) {
    for(int i = 0; i < n; i++) {
        distance[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    distance[start] = 0;
}

int findMinDistance() {
    int min = INF;
    int minIndex = -1;

    for (int v = 0; v < n; v++) {
        if (!visited[v] && distance[v] <= min) {
            min = distance[v];
            minIndex = v;
        }
    }
    
    return minIndex;
}

void dijkstra(int start) {
    initializeSingleSource(start);
    for (int count = 0; count < n - 1; count++) {
        int u = findMinDistance();
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] && 
                distance[u] + graph[u][v] < distance[v]) {
                distance[v] = distance[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
}

void printSolution() {
    printf("Vertex\tDistance from Source\tPath\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t\t", i, distance[i]);
        int current = i;
        while (current != -1) {
            printf("%d ", current);
            current = parent[current];
        }
        printf("\n");
    }
}

void addEdge(int u, int v, int weight) {
    graph[u][v] = weight;
    graph[v][u] = weight;  // undirected graph
}

int main() {
    n = 7; // Number of vertices in the graph

    // Initialize graph with zeros
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }

    // Add edges and their weights
    addEdge(0, 1, 4);
    addEdge(0, 2, 1);
    addEdge(2, 1, 2);
    addEdge(1, 3, 1);
    addEdge(2, 3, 5);
    addEdge(3, 4, 3);
    addEdge(4, 5, 1);
    addEdge(3, 5, 2);
    addEdge(5, 6, 1);
    
    int startVertex = 0; // Starting point for Dijkstra's algorithm
    dijkstra(startVertex);
    printSolution();

    return 0;
}