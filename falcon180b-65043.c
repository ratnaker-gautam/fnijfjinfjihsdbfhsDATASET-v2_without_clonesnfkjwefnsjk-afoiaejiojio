//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define NODE 100
#define INF INT_MAX

typedef struct {
    int x;
    int y;
} Node;

Node map[NODE];
int dist[NODE];
int prev[NODE];
int start, end;

void init() {
    for(int i=0; i<NODE; i++) {
        map[i].x = rand() % 100;
        map[i].y = rand() % 100;
    }

    start = rand() % NODE;
    end = rand() % NODE;

    for(int i=0; i<NODE; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }

    dist[start] = 0;
}

void print_path() {
    int node = end;

    while(node!= -1) {
        printf("%d ", node);
        node = prev[node];
    }

    printf("\n");
}

int heuristic(int a, int b) {
    return abs(map[a].x - map[b].x) + abs(map[a].y - map[b].y);
}

void dijkstra(int src) {
    int u, v, min_dist;

    for(int i=0; i<NODE; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }

    dist[src] = 0;

    for(int i=0; i<NODE-1; i++) {
        for(int j=0; j<NODE; j++) {
            if(dist[j]!= INF && dist[j] + heuristic(j, i) < dist[i]) {
                dist[i] = dist[j] + heuristic(j, i);
                prev[i] = j;
            }
        }
    }

    print_path();
}

int main() {
    init();
    dijkstra(start);

    return 0;
}