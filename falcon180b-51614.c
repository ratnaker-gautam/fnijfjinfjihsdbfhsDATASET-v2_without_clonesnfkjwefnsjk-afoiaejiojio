//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct {
    int node1;
    int node2;
    int weight;
} Link;

int nodeCount = 0;
int linkCount = 0;

int nodeArray[MAX_NODES];
Link linkArray[MAX_LINKS];

void addNode(int node) {
    nodeArray[nodeCount++] = node;
}

void addLink(int node1, int node2, int weight) {
    linkArray[linkCount].node1 = node1;
    linkArray[linkCount].node2 = node2;
    linkArray[linkCount++].weight = weight;
}

void printNodes() {
    printf("Nodes:\n");
    for (int i = 0; i < nodeCount; i++) {
        printf("%d ", nodeArray[i]);
    }
    printf("\n");
}

void printLinks() {
    printf("Links:\n");
    for (int i = 0; i < linkCount; i++) {
        printf("%d-%d (%d)\n", linkArray[i].node1, linkArray[i].node2, linkArray[i].weight);
    }
}

int main() {
    addNode(1);
    addNode(2);
    addNode(3);
    addNode(4);
    addNode(5);

    addLink(1, 2, 10);
    addLink(2, 3, 20);
    addLink(3, 4, 30);
    addLink(4, 5, 40);

    printNodes();
    printLinks();

    return 0;
}