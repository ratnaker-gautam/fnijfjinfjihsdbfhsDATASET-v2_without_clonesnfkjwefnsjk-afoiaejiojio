//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_LINE 1000

typedef struct {
    int id;
    char name[20];
    int numEdges;
    int edges[MAX_EDGES][2];
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

char input[MAX_LINE];
int numNodes, numEdges;
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void addNode(int id, char* name) {
    nodes[numNodes].id = id;
    strcpy(nodes[numNodes].name, name);
    nodes[numNodes].numEdges = 0;
    numNodes++;
}

void addEdge(int from, int to, int weight) {
    edges[numEdges].from = from;
    edges[numEdges].to = to;
    edges[numEdges].weight = weight;
    numEdges++;
}

void buildGraph() {
    while (fgets(input, MAX_LINE, stdin)) {
        char* token = strtok(input, " ");
        if (token == NULL) continue;
        int id = atoi(token);
        char* name = strtok(NULL, " ");
        addNode(id, name);
    }

    while (fgets(input, MAX_LINE, stdin)) {
        char* token = strtok(input, " ");
        if (token == NULL) continue;
        int from = atoi(token);
        token = strtok(NULL, " ");
        int to = atoi(token);
        token = strtok(NULL, " ");
        int weight = atoi(token);
        addEdge(from, to, weight);
    }
}

void printGraph() {
    for (int i = 0; i < numNodes; i++) {
        printf("%d - %s\n", nodes[i].id, nodes[i].name);
        for (int j = 0; j < nodes[i].numEdges; j++) {
            printf("-> %d (%d)\n", edges[i*MAX_EDGES+j].to, edges[i*MAX_EDGES+j].weight);
        }
    }
}

int main() {
    fgets(input, MAX_LINE, stdin);
    sscanf(input, "%d %d", &numNodes, &numEdges);

    buildGraph();

    printGraph();

    return 0;
}