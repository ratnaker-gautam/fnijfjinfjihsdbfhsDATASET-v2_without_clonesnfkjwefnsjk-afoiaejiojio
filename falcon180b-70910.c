//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_VERTEX 100
#define MAX_EDGE 200
#define INFINITY 9999

typedef struct Edge {
    int u;
    int v;
    int weight;
} Edge;

typedef struct Vertex {
    int index;
    int visited;
    int distance;
    int parent;
} Vertex;

void dijkstra(int graph[MAX_VERTEX][MAX_VERTEX], int start, int end) {
    int n = 0;
    for (int i = 0; i < MAX_VERTEX; i++) {
        for (int j = 0; j < MAX_VERTEX; j++) {
            graph[i][j] = INFINITY;
        }
    }
    for (int i = 0; i < MAX_VERTEX; i++) {
        if (i == start) {
            graph[i][i] = 0;
        }
    }
    int distance[MAX_VERTEX];
    for (int i = 0; i < MAX_VERTEX; i++) {
        distance[i] = INFINITY;
    }
    distance[start] = 0;
    for (int i = 0; i < MAX_VERTEX - 1; i++) {
        for (int j = 0; j < MAX_VERTEX - 1; j++) {
            for (int k = 0; k < MAX_VERTEX - 1; k++) {
                if (graph[j][k] > graph[j][i] + graph[i][k]) {
                    graph[j][k] = graph[j][i] + graph[i][k];
                }
            }
        }
    }
    for (int i = 0; i < MAX_VERTEX; i++) {
        int min_distance = INFINITY;
        int u = -1;
        for (int j = 0; j < MAX_VERTEX; j++) {
            if (distance[j] < min_distance &&!graph[i][j]) {
                min_distance = distance[j];
                u = j;
            }
        }
        distance[i] = min_distance;
        if (u!= -1) {
            graph[i][u] = min_distance;
        }
    }
    for (int i = 0; i < MAX_VERTEX - 1; i++) {
        for (int j = 0; j < MAX_VERTEX - 1; j++) {
            if (graph[j][i] + graph[i][j]!= graph[j][j]) {
                printf("Negative cycle detected!\n");
                exit(0);
            }
        }
    }
    for (int i = 0; i < MAX_VERTEX; i++) {
        if (i == end) {
            printf("Vertex %d: distance = %d\n", i, distance[i]);
        }
    }
}

int main() {
    int graph[MAX_VERTEX][MAX_VERTEX] = {{0, 5, INFINITY, INFINITY},
                                          {INFINITY, 0, 3, 7},
                                          {INFINITY, INFINITY, 0, 2},
                                          {INFINITY, INFINITY, INFINITY, 0}};
    int start = 0;
    int end = 3;
    dijkstra(graph, start, end);
    return 0;
}