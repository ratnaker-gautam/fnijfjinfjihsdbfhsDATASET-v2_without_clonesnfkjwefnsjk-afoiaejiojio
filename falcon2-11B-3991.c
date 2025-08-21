//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NODES 100
#define MAX_EDGES 100

struct Node {
    int id;
    int degree;
    int x_pos;
    int y_pos;
};

struct Edge {
    int from;
    int to;
};

struct Node nodes[MAX_NODES];
struct Edge edges[MAX_EDGES];

void createNodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].degree = 0;
        nodes[i].x_pos = 100 * (i % 2) + 50;
        nodes[i].y_pos = 100 * (i / 2) + 50;
    }
}

void createEdges() {
    int i, j;
    for (i = 0; i < MAX_NODES - 1; i++) {
        for (j = i + 1; j < MAX_NODES; j++) {
            edges[i].from = i;
            edges[i].to = j;
            edges[j].from = j;
            edges[j].to = i;
        }
    }
}

void printNodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        printf("%d ", nodes[i].id);
    }
    printf("\n");
}

void printEdges() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].degree > 0) {
            printf("%d->", nodes[i].id);
            int j;
            for (j = 0; j < nodes[i].degree; j++) {
                printf("%d", edges[j].to);
                if (j < nodes[i].degree - 1) {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    int i, j;
    createNodes();
    createEdges();

    printNodes();
    printf("\n");
    printEdges();

    return 0;
}