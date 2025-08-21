//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: excited
#include<stdio.h>
#include<stdlib.h>

#define N 10
#define INF 9999
#define SOURCE 0
#define SINK 9

int graph[N][N];
int dist[N];
int parent[N];

void init_graph() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            graph[i][j] = 0;
        }
    }
    graph[SOURCE][SINK] = 1;
    graph[SINK][SOURCE] = 1;
}

void dijkstra(int start) {
    int i, j, u, v;
    int min_dist = INF;
    int min_node = -1;

    for (i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (i = 0; i < N-1; i++) {
        min_dist = INF;
        for (j = 0; j < N; j++) {
            if (dist[j] < min_dist && graph[j][start]!= 0) {
                min_dist = dist[j];
                min_node = j;
            }
        }

        for (v = 0; v < N; v++) {
            if (graph[min_node][v]!= 0) {
                int new_dist = dist[min_node] + graph[min_node][v];
                if (new_dist < dist[v]) {
                    dist[v] = new_dist;
                    parent[v] = min_node;
                }
            }
        }
    }
}

void print_solution(int end) {
    int v = end;
    while (v!= SOURCE) {
        printf("%d ", v);
        v = parent[v];
    }
    printf("\n");
}

int main() {
    int start, end;

    init_graph();

    printf("Enter the starting node: ");
    scanf("%d", &start);

    printf("Enter the ending node: ");
    scanf("%d", &end);

    dijkstra(start);

    printf("Shortest path from node %d to node %d: ", start, end);
    print_solution(end);

    return 0;
}