//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define NODE_SIZE 20

typedef struct {
    char name[NODE_SIZE];
    int id;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

void addNode(Node nodes[], int count, char name[], int id) {
    if (count >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached\n");
        return;
    }
    strcpy(nodes[count].name, name);
    nodes[count].id = id;
    count++;
}

void addEdge(Edge edges[], int count, int source, int destination, int weight) {
    if (count >= MAX_EDGES) {
        printf("Error: Maximum number of edges reached\n");
        return;
    }
    edges[count].source = source;
    edges[count].destination = destination;
    edges[count].weight = weight;
    count++;
}

void printNodes(Node nodes[], int count) {
    printf("Nodes:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (%d)\n", nodes[i].name, nodes[i].id);
    }
}

void printEdges(Edge edges[], int count) {
    printf("Edges:\n");
    for (int i = 0; i < count; i++) {
        printf("%d -> %d (%d)\n", edges[i].source, edges[i].destination, edges[i].weight);
    }
}

int main() {
    Node nodes[MAX_NODES];
    int nodeCount = 0;
    Edge edges[MAX_EDGES];
    int edgeCount = 0;

    addNode(nodes, nodeCount, "Node 1", 1);
    addNode(nodes, nodeCount, "Node 2", 2);
    addNode(nodes, nodeCount, "Node 3", 3);
    addNode(nodes, nodeCount, "Node 4", 4);
    addNode(nodes, nodeCount, "Node 5", 5);

    addEdge(edges, edgeCount, 1, 2, 10);
    addEdge(edges, edgeCount, 2, 3, 20);
    addEdge(edges, edgeCount, 3, 4, 30);
    addEdge(edges, edgeCount, 4, 5, 40);

    printNodes(nodes, nodeCount);
    printEdges(edges, edgeCount);

    return 0;
}