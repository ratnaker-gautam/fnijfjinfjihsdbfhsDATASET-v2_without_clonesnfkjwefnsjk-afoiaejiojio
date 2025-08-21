//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <complex.h>
#include <tgmath.h>

#define MAXNODES 100
#define MAXEDGES 200
#define INF 1000000000

int n, m, s, t, u, v, w, c, f, i, j, k, l, count=0;
int capacity[MAXEDGES];
int addedge[MAXEDGES];
int parent[MAXEDGES];
int dist[MAXNODES];
int visited[MAXNODES];

void bellmanford(int source) {
    for (i=1; i<=n; i++)
        dist[i] = INF;
    dist[source] = 0;
    for (c=1; c<=n-1; c++) {
        for (i=1; i<=n; i++) {
            for (j=1; j<=n; j++) {
                if (dist[i]!= INF && dist[i] + capacity[k] < dist[j])
                    dist[j] = dist[i] + capacity[k];
            }
        }
    }
    for (i=1; i<=n; i++) {
        if (dist[i] == INF)
            printf("Vertex %d is not reachable from vertex %d\n", i, source);
        else
            printf("Shortest distance from vertex %d to vertex %d is %d\n", source, i, dist[i]);
    }
}

int main() {
    printf("Enter the number of nodes: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);
    printf("Enter the source node: ");
    scanf("%d", &s);
    for (i=1; i<=m; i++) {
        printf("Enter the start node, end node, capacity and cost of edge %d: ", i);
        scanf("%d %d %d %d", &u, &v, &capacity[i], &w);
        addedge[i] = 1;
        if (capacity[i] > w)
            printf("Warning: Capacity of edge %d is greater than its cost.\n", i);
        else if (capacity[i] < 0)
            printf("Warning: Capacity of edge %d is negative.\n", i);
    }
    bellmanford(s);
    return 0;
}