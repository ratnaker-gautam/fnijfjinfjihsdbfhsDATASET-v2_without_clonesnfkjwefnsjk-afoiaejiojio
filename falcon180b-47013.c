//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 500

typedef struct {
    int from;
    int to;
    int cost;
} Edge;

int n; // Number of nodes
int m; // Number of edges
Edge edges[MAX_EDGES]; // Edges
int dist[MAX_NODES]; // Distance from start node
int prev[MAX_NODES]; // Previous node in shortest path
int visited[MAX_NODES]; // Marked as visited

void init() {
    n = 0;
    m = 0;
    memset(dist, -1, sizeof(dist));
}

void addEdge(int from, int to, int cost) {
    edges[m] = (Edge) {from, to, cost};
    m++;
}

void AStarSearch(int start, int end) {
    int i, u, v, minDist;
    int openList[MAX_NODES];
    int openListSize = 0;

    visited[start] = 1;
    dist[start] = 0;

    while (openListSize > 0) {
        minDist = dist[start];
        for (i = 0; i < openListSize; i++) {
            if (dist[openList[i]] < minDist) {
                minDist = dist[openList[i]];
            }
        }

        for (i = 0; i < n; i++) {
            if (visited[i] == 0 && dist[i] == -1) {
                dist[i] = dist[start] + 1;
                prev[i] = start;
            }
        }

        openListSize = 0;
        for (i = 0; i < n; i++) {
            if (visited[i] == 0 && dist[i] >= 0) {
                openList[openListSize++] = i;
            }
        }

        for (i = 0; i < openListSize; i++) {
            u = openList[i];

            for (v = 0; v < m; v++) {
                if (edges[v].from == u && edges[v].to == end) {
                    dist[end] = dist[u] + edges[v].cost;
                    prev[end] = u;
                    break;
                }
            }
        }
    }

    printf("Shortest path: ");
    i = end;
    while (i!= -1) {
        printf("%d ", i);
        i = prev[i];
    }
    printf("\n");
}

int main() {
    init();

    addEdge(0, 1, 5);
    addEdge(0, 2, 3);
    addEdge(1, 3, 2);
    addEdge(2, 4, 1);
    addEdge(3, 4, 4);

    AStarSearch(0, 4);

    return 0;
}