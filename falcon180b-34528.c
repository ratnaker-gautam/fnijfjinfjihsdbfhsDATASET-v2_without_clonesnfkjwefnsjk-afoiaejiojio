//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_LINKS_PER_NODE 10

typedef struct {
    int id;
    char name[32];
    int numLinks;
    int links[MAX_LINKS_PER_NODE];
} Node;

typedef struct {
    int fromNode;
    int toNode;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int numNodes, numLinks;

void addNode(int id, char* name) {
    numNodes++;
    nodes[numNodes-1].id = id;
    strcpy(nodes[numNodes-1].name, name);
    nodes[numNodes-1].numLinks = 0;
}

void addLink(int fromNode, int toNode) {
    numLinks++;
    links[numLinks-1].fromNode = fromNode;
    links[numLinks-1].toNode = toNode;
    nodes[fromNode-1].numLinks++;
    nodes[fromNode-1].links[nodes[fromNode-1].numLinks-1] = numLinks-1;
}

void printNode(int nodeId) {
    printf("Node %d: %s\n", nodeId, nodes[nodeId-1].name);
    printf("Links:\n");
    for(int i=0; i<nodes[nodeId-1].numLinks; i++) {
        int linkId = nodes[nodeId-1].links[i];
        printf("  %d -> %d\n", linkId, nodes[links[linkId].toNode-1].id);
    }
}

void printNetwork() {
    printf("Network Topology:\n");
    for(int i=0; i<numNodes; i++) {
        printNode(i+1);
    }
}

int main() {
    addNode(1, "A");
    addNode(2, "B");
    addNode(3, "C");
    addNode(4, "D");
    addNode(5, "E");

    addLink(1, 2);
    addLink(1, 3);
    addLink(2, 4);
    addLink(2, 5);
    addLink(3, 4);
    addLink(4, 5);

    printNetwork();

    return 0;
}