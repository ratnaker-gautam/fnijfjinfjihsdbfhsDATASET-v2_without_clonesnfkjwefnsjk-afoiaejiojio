//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_NEIGHBORS 4
#define INF INT_MAX

typedef struct {
    int x, y;
} Node;

Node start, end;
Node grid[MAX_NODES];
int num_nodes;
int num_neighbors[MAX_NODES];
int neighbors[MAX_NODES][MAX_NEIGHBORS];
int distances[MAX_NODES];
int predecessors[MAX_NODES];

void initialize() {
    num_nodes = 0;
    start.x = 0;
    start.y = 0;
    end.x = 9;
    end.y = 9;
    grid[num_nodes++] = start;
    grid[num_nodes++] = end;
}

void add_neighbor(int i, int j, int d) {
    if (i >= 0 && i < num_nodes && j >= 0 && j < num_nodes) {
        if (distances[i] + d < distances[j]) {
            distances[j] = distances[i] + d;
            predecessors[j] = i;
        }
    }
}

void a_star() {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        distances[i] = INF;
        predecessors[i] = -1;
    }
    distances[0] = 0;
    for (i = 0; i < num_nodes; i++) {
        for (j = 0; j < num_neighbors[i]; j++) {
            add_neighbor(i, neighbors[i][j], grid[i].x - grid[neighbors[i][j]].x + grid[i].y - grid[neighbors[i][j]].y);
        }
    }
    int curr = 0;
    while (curr!= -1) {
        int next = -1;
        for (i = 0; i < num_nodes; i++) {
            if (distances[i] < INF && (next == -1 || distances[i] < distances[next])) {
                next = i;
            }
        }
        curr = next;
        for (i = 0; i < num_neighbors[curr]; i++) {
            add_neighbor(curr, neighbors[curr][i], grid[curr].x - grid[neighbors[curr][i]].x + grid[curr].y - grid[neighbors[curr][i]].y);
        }
    }
    printf("Path: ");
    i = end.x * num_nodes + end.y;
    while (i!= -1) {
        printf("%d ", i);
        j = predecessors[i];
        i = j;
    }
    printf("\n");
}

int main() {
    initialize();
    a_star();
    return 0;
}