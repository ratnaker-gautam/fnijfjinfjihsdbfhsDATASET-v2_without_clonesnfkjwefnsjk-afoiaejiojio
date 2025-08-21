//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum number of nodes and connections
#define MAX_NODES 100
#define MAX_CONNECTIONS 10

// Structure to represent a node in the network
typedef struct {
    char name[50];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

// Structure to represent the network topology
typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
} NetworkTopology;

// Function prototypes
void addNode(NetworkTopology* topology, char* name);
void addConnection(NetworkTopology* topology, char* source, char* destination);
void displayTopology(NetworkTopology* topology);
void clearTopology(NetworkTopology* topology);

int main() {
    NetworkTopology topology;
    topology.node_count = 0;

    // Adding nodes to the network
    addNode(&topology, "Router1");
    addNode(&topology, "Switch1");
    addNode(&topology, "PC1");
    addNode(&topology, "PC2");
    addNode(&topology, "Server1");

    // Adding connections
    addConnection(&topology, "Router1", "Switch1");
    addConnection(&topology, "Switch1", "PC1");
    addConnection(&topology, "Switch1", "PC2");
    addConnection(&topology, "Router1", "Server1");

    // Display the network topology
    displayTopology(&topology);

    // Clean up before exit
    clearTopology(&topology);
    return 0;
}

// Function to add a node to the topology
void addNode(NetworkTopology* topology, char* name) {
    if (topology->node_count < MAX_NODES) {
        strcpy(topology->nodes[topology->node_count].name, name);
        topology->nodes[topology->node_count].connection_count = 0;
        topology->node_count++;
        printf("Node %s added to the network.\n", name);
    } else {
        printf("Unable to add node %s: Maximum node limit reached.\n", name);
    }
}

// Function to add a connection between two nodes
void addConnection(NetworkTopology* topology, char* source, char* destination) {
    int src_idx = -1, dest_idx = -1;

    // Find source and destination nodes
    for (int i = 0; i < topology->node_count; i++) {
        if (strcmp(topology->nodes[i].name, source) == 0) {
            src_idx = i;
        }
        if (strcmp(topology->nodes[i].name, destination) == 0) {
            dest_idx = i;
        }
    }

    // Check if both nodes were found
    if (src_idx != -1 && dest_idx != -1) {
        if (topology->nodes[src_idx].connection_count < MAX_CONNECTIONS) {
            topology->nodes[src_idx].connections[topology->nodes[src_idx].connection_count] = dest_idx;
            topology->nodes[src_idx].connection_count++;
            printf("Connection added from %s to %s.\n", source, destination);
        } else {
            printf("Unable to add connection from %s to %s: Maximum connections exceeded.\n", source, destination);
        }
    } else {
        printf("Connection cannot be added: One or both nodes not found.\n");
    }
}

// Function to display the current network topology
void displayTopology(NetworkTopology* topology) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < topology->node_count; i++) {
        printf("Node: %s\n", topology->nodes[i].name);
        printf("Connected to: ");
        for (int j = 0; j < topology->nodes[i].connection_count; j++) {
            printf("%s ", topology->nodes[topology->nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

// Function to clear the topology data
void clearTopology(NetworkTopology* topology) {
    topology->node_count = 0;
    printf("Network topology cleared.\n");
}