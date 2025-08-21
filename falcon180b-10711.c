//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_SIZE 100
#define NO_PARENT -1

void dijkstra(int graph[MAX_SIZE][MAX_SIZE], int source, int destination) {
    int distance[MAX_SIZE] = {0};
    int visited[MAX_SIZE] = {0};
    int parent[MAX_SIZE] = {0};

    distance[source] = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (graph[source][i]!= 0) {
            parent[i] = source;
        }
    }

    int count = 0;
    while (count < MAX_SIZE - 1) {
        int min_distance = INT_MAX;
        int u = -1;

        for (int i = 0; i < MAX_SIZE; i++) {
            if (visited[i] == 0 && distance[i] <= min_distance) {
                min_distance = distance[i];
                u = i;
            }
        }

        visited[u] = 1;
        count++;

        for (int v = 0; v < MAX_SIZE; v++) {
            if (graph[u][v]!= 0 &&!visited[v]) {
                int new_distance = distance[u] + graph[u][v];

                if (new_distance < distance[v]) {
                    distance[v] = new_distance;
                    parent[v] = u;
                }
            }
        }
    }

    int path[MAX_SIZE];
    int path_length = 0;
    int current_node = destination;

    while (current_node!= NO_PARENT) {
        path[path_length++] = current_node;
        current_node = parent[current_node];
    }

    path[path_length++] = source;
    printf("Shortest path: ");

    for (int i = path_length - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }

    printf("\n");
}

int main() {
    int graph[MAX_SIZE][MAX_SIZE] = {{0, 5, 1, 0, 0},
                                      {5, 0, 0, 1, 0},
                                      {1, 0, 0, 5, 0},
                                      {0, 1, 5, 0, 0},
                                      {0, 0, 0, 0, 2}};

    dijkstra(graph, 0, 4);

    return 0;
}