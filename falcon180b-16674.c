//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    char name[20];
    int id;
    bool visited;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void addNode(char* name) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (!nodes[i].visited) {
            strcpy(nodes[i].name, name);
            nodes[i].id = i;
            nodes[i].visited = true;
            break;
        }
    }
}

void addEdge(int source, int destination, int weight) {
    Edge edge;
    edge.source = source;
    edge.destination = destination;
    edge.weight = weight;
    int i;
    for (i = 0; i < MAX_EDGES; i++) {
        if (!edges[i].source &&!edges[i].destination) {
            edges[i] = edge;
            break;
        }
    }
}

void printGraph() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].visited) {
            printf("%s (%d)\n", nodes[i].name, nodes[i].id);
        }
    }
    printf("\n");
    for (i = 0; i < MAX_EDGES; i++) {
        if (edges[i].source && edges[i].destination) {
            printf("Edge from %d to %d with weight %d\n", edges[i].source, edges[i].destination, edges[i].weight);
        }
    }
}

int main() {
    addNode("Node A");
    addNode("Node B");
    addNode("Node C");
    addNode("Node D");
    addNode("Node E");
    addEdge(0, 1, 5);
    addEdge(0, 2, 3);
    addEdge(1, 3, 2);
    addEdge(2, 4, 1);
    printGraph();
    return 0;
}