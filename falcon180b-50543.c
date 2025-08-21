//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 9999999

int n, m;
int graph[MAX_NODES][MAX_EDGES];
int dist[MAX_NODES];

void init(int nodes, int edges) {
    n = nodes;
    m = edges;
    memset(graph, 0, sizeof(graph));
}

void addEdge(int u, int v, int w) {
    graph[u][m++] = v;
    graph[v][m++] = u;
    graph[u][m++] = w;
    graph[v][m++] = w;
}

void dijkstra(int start) {
    int i, j, u, v;
    for (i = 0; i < n; i++)
        dist[i] = INF;
    dist[start] = 0;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n; j++) {
            for (u = 0; u < m; u++) {
                v = graph[j][u];
                if (dist[j]!= INF && dist[j] + graph[j][u] < dist[v])
                    dist[v] = dist[j] + graph[j][u];
            }
        }
    }
}

int main() {
    int i, j, u, v, w;
    char line[100];
    FILE *fp;

    fp = fopen("network.txt", "r");
    fscanf(fp, "%d %d\n", &n, &m);
    init(n, m);

    while (fgets(line, 100, fp)!= NULL) {
        sscanf(line, "%d %d %d\n", &u, &v, &w);
        addEdge(u, v, w);
    }

    fclose(fp);

    printf("Vertex\t Distance from Source\n");
    dijkstra(0);

    for (i = 0; i < n; i++)
        printf("%d \t %d\n", i, dist[i]);

    return 0;
}