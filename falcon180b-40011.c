//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LABEL_LEN 20

typedef struct {
    int id;
    char label[MAX_LABEL_LEN];
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void addNode(int id, char* label) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].id == -1) {
            nodes[i].id = id;
            strcpy(nodes[i].label, label);
            return;
        }
    }
    printf("Error: Maximum number of nodes reached.\n");
    exit(1);
}

void addEdge(int src, int dest, int weight) {
    int i;
    for (i = 0; i < MAX_EDGES; i++) {
        if (edges[i].src == -1) {
            edges[i].src = src;
            edges[i].dest = dest;
            edges[i].weight = weight;
            return;
        }
    }
    printf("Error: Maximum number of edges reached.\n");
    exit(1);
}

void printNodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].id!= -1) {
            printf("%d - %s\n", nodes[i].id, nodes[i].label);
        }
    }
}

void printEdges() {
    int i;
    for (i = 0; i < MAX_EDGES; i++) {
        if (edges[i].src!= -1) {
            printf("%d -> %d (%d)\n", edges[i].src, edges[i].dest, edges[i].weight);
        }
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = -1;
    }
    for (i = 0; i < MAX_EDGES; i++) {
        edges[i].src = -1;
    }

    addNode(1, "Node 1");
    addNode(2, "Node 2");
    addNode(3, "Node 3");

    addEdge(1, 2, 10);
    addEdge(2, 3, 20);
    addEdge(3, 1, 30);

    printNodes();
    printEdges();

    return 0;
}