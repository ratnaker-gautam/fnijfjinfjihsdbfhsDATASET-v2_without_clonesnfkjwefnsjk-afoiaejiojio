//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to find the shortest path between two nodes using Dijkstra's algorithm
void dijkstra(int graph[100][100], int start, int end, int n) {
    int visited[100] = {0};
    int distance[100] = {0};
    int previous[100] = {0};

    distance[start] = 0;
    for (int i = 0; i < n; i++) {
        int min = 10000;
        int min_index = -1;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && distance[j] < min) {
                min = distance[j];
                min_index = j;
            }
        }
        visited[min_index] = 1;
        for (int k = 0; k < n; k++) {
            if (!visited[k] && graph[min_index][k] && distance[min_index] + graph[min_index][k] < distance[k]) {
                distance[k] = distance[min_index] + graph[min_index][k];
                previous[k] = min_index;
            }
        }
    }

    printf("Shortest path from %d to %d is:\n", start, end);
    printf("Distance: %d\n", distance[end]);
    printf("Previous node: %d\n", previous[end]);
}

// Function to print the graph
void printGraph(int graph[100][100], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int graph[100][100] = {
        {0, 5, 0, 0, 0, 0, 0},
        {5, 0, 8, 0, 0, 0, 0},
        {0, 8, 0, 7, 0, 4, 0},
        {0, 0, 7, 0, 9, 14, 0},
        {0, 0, 0, 9, 0, 10, 0},
        {0, 0, 4, 14, 10, 0, 2},
        {0, 0, 0, 0, 0, 2, 0}
    };
    int n = 7;
    int start = 0;
    int end = 6;

    dijkstra(graph, start, end, n);
    printGraph(graph, n);

    return 0;
}