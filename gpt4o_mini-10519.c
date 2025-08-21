//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_CONNECTIONS 10

typedef struct {
    char name[20];
    int connections[MAX_CONNECTIONS];
    int connectionCount;
} Node;

Node network[MAX_NODES];
int nodeCount = 0;

void initializeNode(Node* node, const char* name) {
    strcpy(node->name, name);
    node->connectionCount = 0;
}

void addConnection(Node* nodeA, Node* nodeB) {
    if (nodeA->connectionCount < MAX_CONNECTIONS && nodeB->connectionCount < MAX_CONNECTIONS) {
        nodeA->connections[nodeA->connectionCount++] = nodeB - network;  // Store index of nodeB
        nodeB->connections[nodeB->connectionCount++] = nodeA - network;  // Store index of nodeA
    } else {
        printf("Connection limit reached for nodes!\n");
    }
}

void printNetworkTopology() {
    printf("=== Survivors Network Topology ===\n");
    for (int i = 0; i < nodeCount; i++) {
        printf("Node %s: ", network[i].name);
        for (int j = 0; j < network[i].connectionCount; j++) {
            printf("%s ", network[network[i].connections[j]].name);
        }
        printf("\n");
    }
}

void createNetwork() {
    initializeNode(&network[nodeCount++], "Base");
    initializeNode(&network[nodeCount++], "Scout Team 1");
    initializeNode(&network[nodeCount++], "Scout Team 2");
    initializeNode(&network[nodeCount++], "Supplies Depot");
    initializeNode(&network[nodeCount++], "Radio Tower");
    initializeNode(&network[nodeCount++], "Defensive Perimeter");
    
    addConnection(&network[0], &network[1]); // Base <-> Scout Team 1
    addConnection(&network[0], &network[2]); // Base <-> Scout Team 2
    addConnection(&network[0], &network[3]); // Base <-> Supplies Depot
    addConnection(&network[2], &network[4]); // Scout Team 2 <-> Radio Tower
    addConnection(&network[3], &network[5]); // Supplies Depot <-> Defensive Perimeter
    addConnection(&network[4], &network[5]); // Radio Tower <-> Defensive Perimeter
}

int main() {
    printf("=== Welcome to the Network Mapper of the Apocalypse ===\n");
    createNetwork();
    printNetworkTopology();

    // Adding another node dynamically
    char newNodeName[20];
    printf("Enter name for new Survivor Node: ");
    scanf("%s", newNodeName);
    initializeNode(&network[nodeCount++], newNodeName);
    addConnection(&network[0], &network[nodeCount - 1]); // Connect to Base

    printNetworkTopology();
    
    // Saving network in a file
    FILE *file = fopen("survivor_network.txt", "w");
    if (file) {
        for (int i = 0; i < nodeCount; i++) {
            fprintf(file, "Node: %s, Connections: ", network[i].name);
            for (int j = 0; j < network[i].connectionCount; j++) {
                fprintf(file, "%s ", network[network[i].connections[j]].name);
            }
            fprintf(file, "\n");
        }
        fclose(file);
        printf("Network topology has been saved to survivor_network.txt\n");
    } else {
        printf("Failed to save network topology.\n");
    }

    return 0;
}