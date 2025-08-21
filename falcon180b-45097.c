//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 99999

struct Node {
    int id;
    int x;
    int y;
};

struct Edge {
    int u;
    int v;
    int cost;
};

struct Node node[MAX_NODES];
struct Edge edge[MAX_EDGES];
int n, m;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        node[i].id = i;
        node[i].x = rand() % 100;
        node[i].y = rand() % 100;
    }
    printf("Enter the number of nodes and edges: ");
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
        int u, v, c;
        scanf("%d%d%d", &u, &v, &c);
        edge[i].u = u;
        edge[i].v = v;
        edge[i].cost = c;
    }
}

void dijkstra(int start) {
    int dist[MAX_NODES];
    int visited[MAX_NODES];
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[start] = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            int u = edge[j].u;
            int v = edge[j].v;
            int c = edge[j].cost;
            if (dist[u]!= INF && dist[u] + c < dist[v]) {
                dist[v] = dist[u] + c;
            }
        }
    }
    printf("Vertex\tDistance from Source\n");
    for (int i = 0; i < n; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    init();
    dijkstra(0);
    return 0;
}