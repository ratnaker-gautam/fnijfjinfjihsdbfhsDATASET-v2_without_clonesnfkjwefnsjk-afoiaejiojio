//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

// Struct to represent a node in the network
typedef struct {
    int id; // Unique identifier for the node
    char name[20]; // Name of the node
    int degree; // Number of edges connected to the node
} Node;

// Struct to represent an edge in the network
typedef struct {
    int src; // Source node ID
    int dest; // Destination node ID
    int weight; // Weight of the edge
} Edge;

// Function to add an edge to the network
void addEdge(Edge* edges, int numEdges, int src, int dest, int weight) {
    if (numEdges == MAX_EDGES) {
        printf("Error: Maximum number of edges reached.\n");
        return;
    }
    edges[numEdges].src = src;
    edges[numEdges].dest = dest;
    edges[numEdges].weight = weight;
    numEdges++;
}

// Function to print the network topology
void printNetwork(Node* nodes, int numNodes, Edge* edges, int numEdges) {
    printf("Network Topology:\n");
    for (int i = 0; i < numNodes; i++) {
        printf("Node %d: %s (Degree: %d)\n", nodes[i].id, nodes[i].name, nodes[i].degree);
    }
    printf("\n");
    for (int i = 0; i < numEdges; i++) {
        printf("Edge %d: (%d, %d, %d)\n", i, edges[i].src, edges[i].dest, edges[i].weight);
    }
}

int main() {
    // Initialize network
    Node nodes[MAX_NODES];
    int numNodes = 0;
    Edge edges[MAX_EDGES];
    int numEdges = 0;

    // Add nodes to the network
    nodes[numNodes].id = 1;
    strcpy(nodes[numNodes].name, "Node A");
    numNodes++;
    nodes[numNodes].id = 2;
    strcpy(nodes[numNodes].name, "Node B");
    numNodes++;
    nodes[numNodes].id = 3;
    strcpy(nodes[numNodes].name, "Node C");
    numNodes++;

    // Add edges to the network
    addEdge(edges, numEdges, 1, 2, 10);
    addEdge(edges, numEdges, 1, 3, 20);
    addEdge(edges, numEdges, 2, 3, 30);

    // Print the network topology
    printNetwork(nodes, numNodes, edges, numEdges);

    return 0;
}