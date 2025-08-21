//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
#define MAX_V 100
#define MAX_E (MAX_V * MAX_V)

int v, e, s, t;
int adj[MAX_E][2];
int dist[MAX_V];
int parent[MAX_V];
int visited[MAX_V];

void init() {
    for (int i = 0; i < MAX_E; i++) {
        adj[i][0] = -1;
        adj[i][1] = -1;
    }
}

void add_edge(int u, int v, int w) {
    adj[e][0] = u;
    adj[e][1] = v;
    adj[e][2] = w;
    e++;
}

void dijkstra(int start) {
    for (int i = 0; i < v; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < v - 1; i++) {
        int u = -1;
        int min_dist = INF;

        for (int j = 0; j < v; j++) {
            if (!visited[j] && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (int j = 0; j < v; j++) {
            int v = adj[u][0] == j? adj[u][1] : adj[u][0];
            int new_dist = dist[u] + adj[u][2];

            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                parent[v] = u;
            }
        }
    }
}

void print_path(int end) {
    if (parent[end] == -1) {
        printf("No path found\n");
        return;
    }

    printf("Path: ");
    int u = end;

    while (u!= -1) {
        printf("%d ", u);
        u = parent[u];
    }

    printf("\n");
}

int main() {
    init();

    int m;
    scanf("%d %d", &v, &m);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);

        add_edge(u, v, w);
    }

    int s, t;
    scanf("%d %d", &s, &t);

    dijkstra(s);
    print_path(t);

    return 0;
}