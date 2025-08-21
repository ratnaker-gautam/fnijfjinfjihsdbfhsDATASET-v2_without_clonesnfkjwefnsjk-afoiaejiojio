//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_VERTEX 1000
#define MAX_EDGE 2000
#define INF 0x3f3f3f3f

typedef struct {
    int to, next;
} Edge;

Edge edge[MAX_EDGE];
int edge_cnt = 0;

typedef struct {
    int id, degree;
    int *adj;
} Vertex;

Vertex vertex[MAX_VERTEX];
int vertex_cnt = 0;

void add_edge(int u, int v) {
    Edge e = {v, vertex[u].degree};
    vertex[u].degree++;
    vertex[v].degree++;
    edge[edge_cnt++] = e;
    vertex[u].adj = (int*)realloc(vertex[u].adj, sizeof(int) * vertex[u].degree);
    vertex[u].adj[vertex[u].degree - 1] = v;
}

void dijkstra(int start, int end) {
    int i, j, u, v;
    int dist[MAX_VERTEX];
    int visited[MAX_VERTEX];

    for (i = 0; i < vertex_cnt; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start] = 0;

    for (i = 0; i < vertex_cnt - 1; i++) {
        int min_dist = INF;
        int u = -1;

        for (j = 0; j < vertex_cnt; j++) {
            if (!visited[j] && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (j = 0; j < vertex[u].degree; j++) {
            v = vertex[u].adj[j];
            int new_dist = dist[u] + 1;

            if (new_dist < dist[v]) {
                dist[v] = new_dist;
            }
        }
    }

    printf("Shortest distance from %d to %d: %d\n", start, end, dist[end]);
}

int main() {
    int i, j, u, v, start, end;

    srand(time(NULL));

    for (i = 0; i < MAX_VERTEX; i++) {
        vertex[i].id = i;
        vertex[i].degree = 0;
        vertex[i].adj = NULL;
    }

    for (i = 0; i < MAX_EDGE; i++) {
        edge[i].to = -1;
        edge[i].next = -1;
    }

    vertex_cnt = 0;
    edge_cnt = 0;

    for (i = 0; i < 10; i++) {
        vertex[vertex_cnt].id = i;
        vertex_cnt++;
    }

    for (i = 0; i < 20; i++) {
        u = rand() % vertex_cnt;
        v = rand() % vertex_cnt;

        if (u!= v) {
            add_edge(u, v);
        }
    }

    start = rand() % vertex_cnt;
    end = rand() % vertex_cnt;

    dijkstra(start, end);

    return 0;
}