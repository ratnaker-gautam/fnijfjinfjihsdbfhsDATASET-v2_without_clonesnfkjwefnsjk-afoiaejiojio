//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NODES 10
#define EDGES 20
#define INF 9999

struct node {
    char name[10];
    int parent;
    int distance;
};

struct edge {
    int src;
    int dest;
    int weight;
};

struct edge edges[EDGES] = {
    {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11}, {2, 3, 7},
    {2, 5, 4}, {2, 8, 2}, {3, 4, 9}, {3, 5, 14}, {4, 5, 10},
    {5, 6, 2}, {6, 7, 1}, {6, 8, 6}, {7, 8, 7}, {8, 9, 2}
};

struct node nodes[NODES] = {{"A", -1, INF}, {"B", -1, INF}, {"C", -1, INF}, {"D", -1, INF}, {"E", -1, INF}, {"F", -1, INF}, {"G", -1, INF}, {"H", -1, INF}, {"I", -1, INF}, {"J", -1, INF}};

void dijkstra(int start) {
    int i, j, u, v;
    struct node *curr_node = &nodes[start];

    for (i = 0; i < NODES; i++) {
        if (i!= start) {
            curr_node->distance = INF;
            curr_node->parent = -1;
        }
    }

    curr_node->distance = 0;

    for (i = 0; i < NODES - 1; i++) {
        for (j = 0; j < EDGES; j++) {
            u = edges[j].src;
            v = edges[j].dest;

            if (curr_node->distance!= INF && curr_node->distance + edges[j].weight < nodes[v].distance) {
                nodes[v].distance = curr_node->distance + edges[j].weight;
                nodes[v].parent = u;
            }
        }
    }
}

int main() {
    int i, start, end;

    srand(time(0));
    start = rand() % NODES;
    end = rand() % NODES;

    dijkstra(start);

    printf("Shortest path from node %s to node %s:\n", nodes[start].name, nodes[end].name);
    i = end;

    while (i!= -1) {
        printf("%s ", nodes[i].name);
        i = nodes[i].parent;
    }

    printf("\n");

    return 0;
}