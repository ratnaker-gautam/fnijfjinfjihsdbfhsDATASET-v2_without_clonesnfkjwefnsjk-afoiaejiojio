//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX
#define V 4
#define E 6

int dist[V][V];
int parent[V][V];

void init() {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = INF;
        }
    }
}

void dijkstra(int start, int end) {
    int u, v;
    for (int i = 0; i < V; i++) {
        dist[start][i] = 0;
    }
    dist[start][end] = 0;
    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < V - 1; j++) {
            for (int k = 0; k < E; k++) {
                u = rand() % V;
                v = rand() % V;
                if (dist[u][j]!= INF && dist[u][j] + dist[j][v] < dist[u][v]) {
                    dist[u][v] = dist[u][j] + dist[j][v];
                    parent[u][v] = j;
                }
            }
        }
    }
}

void print_solution(int end) {
    int u = end;
    while (u!= -1) {
        printf("%d ", u + 1);
        u = parent[u][end];
    }
}

int main() {
    srand(time(NULL));
    init();
    dijkstra(0, 3);
    print_solution(3);
    return 0;
}