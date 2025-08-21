//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct Node {
    char name[50];
    int id;
} Node;

typedef struct Edge {
    int src;
    int dest;
    int weight;
} Edge;

typedef struct Graph {
    Node nodes[MAX_NODES];
    Edge edges[MAX_EDGES];
    int nodeCount;
    int edgeCount;
} Graph;

// Function prototypes
void addNode(Graph* graph, const char* name);
void addEdge(Graph* graph, int src, int dest, int weight);
void printGraph(const Graph* graph);
void displayTopology(const Graph* graph);
int findNodeByName(const Graph* graph, const char* name);

int main() {
    Graph graph;
    graph.nodeCount = 0;
    graph.edgeCount = 0;

    // Adding nodes to the graph
    addNode(&graph, "Router1");
    addNode(&graph, "Switch1");
    addNode(&graph, "Server1");
    addNode(&graph, "PC1");

    // Adding edges (connections) between nodes
    addEdge(&graph, 0, 1, 1); // Router1 to Switch1
    addEdge(&graph, 1, 2, 1); // Switch1 to Server1
    addEdge(&graph, 1, 3, 1); // Switch1 to PC1
    
    // Display the network topology
    displayTopology(&graph);

    return 0;
}

void addNode(Graph* graph, const char* name) {
    if (graph->nodeCount >= MAX_NODES) {
        printf("Node limit reached. Cannot add more nodes.\n");
        return;
    }
    strcpy(graph->nodes[graph->nodeCount].name, name);
    graph->nodes[graph->nodeCount].id = graph->nodeCount;
    graph->nodeCount++;
}

void addEdge(Graph* graph, int src, int dest, int weight) {
    if (graph->edgeCount >= MAX_EDGES) {
        printf("Edge limit reached. Cannot add more edges.\n");
        return;
    }
    graph->edges[graph->edgeCount].src = src;
    graph->edges[graph->edgeCount].dest = dest;
    graph->edges[graph->edgeCount].weight = weight;
    graph->edgeCount++;
}

void printGraph(const Graph* graph) {
    for (int i = 0; i < graph->edgeCount; i++) {
        printf("Edge from %s to %s with weight %d\n",
               graph->nodes[graph->edges[i].src].name,
               graph->nodes[graph->edges[i].dest].name,
               graph->edges[i].weight);
    }
}

void displayTopology(const Graph* graph) {
    printf("Network Topology:\n");
    for (int i = 0; i < graph->nodeCount; i++) {
        printf("Node %d: %s\n", graph->nodes[i].id, graph->nodes[i].name);
    }
    printGraph(graph);
}

int findNodeByName(const Graph* graph, const char* name) {
    for (int i = 0; i < graph->nodeCount; i++) {
        if (strcmp(graph->nodes[i].name, name) == 0) {
            return i; // Return node index
        }
    }
    return -1; // Node not found
}