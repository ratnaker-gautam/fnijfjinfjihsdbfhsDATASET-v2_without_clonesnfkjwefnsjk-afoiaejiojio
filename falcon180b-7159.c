//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

Edge edges[MAX_EDGES];
int nEdges;

typedef struct {
    int id;
    int visited;
    int parent;
    int gScore;
    int hScore;
} Node;

Node nodes[MAX_NODES];
int nNodes;

void addEdge(int start, int end, int weight) {
    Edge edge = {start, end, weight};
    edges[nEdges++] = edge;
}

void initNodes() {
    for (int i = 0; i < nNodes; i++) {
        nodes[i].gScore = INF;
        nodes[i].hScore = INF;
    }
}

void initStart() {
    nodes[0].gScore = 0;
    nodes[0].hScore = 0;
}

void printPath(int end) {
    int node = end;
    while (node!= -1) {
        printf("%d ", node);
        node = nodes[node].parent;
    }
}

int heuristic(int start, int end) {
    int dx = end % 10 - start % 10;
    int dy = end / 10 - start / 10;

    return abs(dx) + abs(dy);
}

void aStar(int start, int end) {
    initNodes();
    initStart();

    int openList[MAX_NODES];
    int nOpen = 1;
    openList[0] = 0;

    while (nOpen > 0) {
        int minF = INF;
        int u = -1;

        for (int i = 0; i < nOpen; i++) {
            int v = openList[i];

            if (nodes[v].gScore + nodes[v].hScore < minF) {
                minF = nodes[v].gScore + nodes[v].hScore;
                u = v;
            }
        }

        if (u == -1) {
            break;
        }

        for (int v = 0; v < nNodes; v++) {
            if (nodes[v].visited == 0 && edges[nodes[v].id].end == u) {
                int newG = nodes[u].gScore + edges[nodes[v].id].weight;

                if (newG < nodes[v].gScore) {
                    nodes[v].gScore = newG;
                    nodes[v].hScore = heuristic(v, end);
                    nodes[v].parent = u;

                    if (nodes[v].visited == 0) {
                        openList[nOpen++] = v;
                    }
                }
            }
        }
    }

    printPath(end);
}

int main() {
    int start = 1;
    int end = 10;

    addEdge(start, 2, 1);
    addEdge(start, 3, 2);
    addEdge(2, 4, 1);
    addEdge(2, 5, 3);
    addEdge(3, 6, 1);
    addEdge(4, 6, 1);
    addEdge(4, 7, 1);
    addEdge(5, 8, 1);
    addEdge(6, 8, 1);
    addEdge(7, 9, 1);
    addEdge(8, 9, 2);
    addEdge(8, 10, 1);

    aStar(start, end);

    return 0;
}