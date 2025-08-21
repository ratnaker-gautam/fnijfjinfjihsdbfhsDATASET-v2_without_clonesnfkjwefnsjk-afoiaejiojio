//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <limits.h>

#define MAX_NODES 10

// Function to find the node with the smallest distance that hasn't been visited
int get_min_distance_node(int distances[], int visited[], int n) {
    int min_distance = INT_MAX;
    int min_index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && distances[i] < min_distance) {
            min_distance = distances[i];
            min_index = i;
        }
    }
    return min_index;
}

// Function to implement Dijkstra's algorithm
void dijkstra(int graph[MAX_NODES][MAX_NODES], int n, int start_node) {
    int distances[MAX_NODES];
    int visited[MAX_NODES] = {0};

    // Initialize distances and visited nodes
    for (int i = 0; i < n; i++) {
        distances[i] = INT_MAX;
        visited[i] = 0;
    }
    distances[start_node] = 0;

    for (int count = 0; count < n - 1; count++) {
        // Get the nearest unvisited node
        int u = get_min_distance_node(distances, visited, n);
        visited[u] = 1;

        // Update distances for the neighbors of the picked node
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] && distances[u] != INT_MAX
                && distances[u] + graph[u][v] < distances[v]) {
                distances[v] = distances[u] + graph[u][v];
            }
        }
    }

    // Print the shortest distances from the start node
    printf("Vertex\t Distance from Source Node %d\n", start_node);
    for (int i = 0; i < n; i++) {
        printf("%d\t\t %d\n", i, distances[i]);
    }
}

int main() {
    int graph[MAX_NODES][MAX_NODES] = {
        {0, 4, 0, 0, 0, 0, 0, 8, 0, 0},
        {4, 0, 8, 0, 0, 0, 0, 11, 0, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2, 0},
        {0, 0, 7, 0, 9, 14, 0, 0, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0, 0},
        {0, 0, 4, 14, 10, 0, 2, 0, 0, 0},
        {0, 0, 0, 0, 0, 2, 0, 1, 6, 0},
        {8, 11, 0, 0, 0, 0, 1, 0, 7, 0},
        {0, 0, 2, 0, 0, 0, 6, 7, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    int n = 9; // Number of nodes
    int start_node = 0; // Starting node

    dijkstra(graph, n, start_node);

    return 0;
}