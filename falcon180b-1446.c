//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NODES 20
#define EDGES 10
#define INF 9999

int graph[NODES][NODES] = { {0} };
int dist[NODES] = {INF};
int parent[NODES] = { -1 };

void init_graph() {
    for (int i = 0; i < NODES; i++) {
        for (int j = 0; j < NODES; j++) {
            graph[i][j] = rand() % 101;
        }
    }

    for (int i = 0; i < EDGES; i++) {
        int u = rand() % NODES;
        int v = rand() % NODES;
        graph[u][v] = graph[v][u] = 0;
    }

    for (int i = 0; i < NODES; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
}

void dijkstra(int start) {
    dist[start] = 0;

    for (int i = 0; i < NODES - 1; i++) {
        int u = -1;
        int min_dist = INF;

        for (int j = 0; j < NODES; j++) {
            if (dist[j] < min_dist && dist[j]!= INF) {
                min_dist = dist[j];
                u = j;
            }
        }

        dist[u] = INF;

        for (int v = 0; v < NODES; v++) {
            if (graph[u][v]!= INF && dist[u]!= INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
}

void print_solution(int end) {
    if (parent[end] == -1) {
        printf("No path found.\n");
        return;
    }

    printf("Path: %d ", end);

    while (parent[end]!= -1) {
        end = parent[end];
        printf("%d ", end);
    }

    printf("\nTotal cost: %d\n", dist[end]);
}

int main() {
    srand(time(NULL));
    init_graph();

    int start, end;
    printf("Enter start and end nodes: ");
    scanf("%d %d", &start, &end);

    dijkstra(start);
    print_solution(end);

    return 0;
}