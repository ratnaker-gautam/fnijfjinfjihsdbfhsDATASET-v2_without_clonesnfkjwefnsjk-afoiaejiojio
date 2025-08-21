//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define NODES 100
#define EDGES 200

int graph[NODES][NODES];
int dist[NODES];
int parent[NODES];
int start, end;
int max_dist = INT_MAX;

void init_graph() {
    for (int i = 0; i < NODES; i++) {
        for (int j = 0; j < NODES; j++) {
            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = rand() % (max_dist - 1) + 1;
            }
        }
    }
}

void dijkstra(int source) {
    for (int i = 0; i < NODES; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (int i = 0; i < NODES - 1; i++) {
        int u = find_min_dist(dist, parent);
        for (int j = 0; j < NODES; j++) {
            if (graph[u][j] > 0 && dist[u]!= INT_MAX && dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }
}

int find_min_dist(int dist[], int parent[]) {
    int min_dist = INT_MAX;
    int u = 0;

    for (int i = 0; i < NODES; i++) {
        if (dist[i] <= min_dist && parent[i]!= -1) {
            min_dist = dist[i];
            u = i;
        }
    }

    return u;
}

void print_path(int end) {
    if (parent[end] == -1) {
        printf("No path found!\n");
        return;
    }

    printf("Path from node 0 to node %d:\n", end);
    int v = end;
    while (v!= -1) {
        printf("%d ", v);
        v = parent[v];
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_graph();

    printf("Enter the start node: ");
    scanf("%d", &start);
    printf("Enter the end node: ");
    scanf("%d", &end);

    dijkstra(start);
    print_path(end);

    return 0;
}