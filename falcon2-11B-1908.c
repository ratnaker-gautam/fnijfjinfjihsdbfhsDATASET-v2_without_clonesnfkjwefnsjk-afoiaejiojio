//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in the network
typedef struct {
    char ip[15];
    char mac[18];
    char port;
    int vlan;
} Node;

// Function to print the network topology
void printTopology(Node* nodes, int numNodes) {
    for (int i = 0; i < numNodes; i++) {
        printf("%s, %s, %d, %d\n", nodes[i].ip, nodes[i].mac, nodes[i].port, nodes[i].vlan);
    }
}

// Function to add a new node to the network
void addNode(Node* nodes, int* numNodes, char* ip, char* mac, char port, int vlan) {
    Node newNode;
    strncpy(newNode.ip, ip, 15);
    strncpy(newNode.mac, mac, 18);
    newNode.port = port;
    newNode.vlan = vlan;
    nodes[*numNodes] = newNode;
    (*numNodes)++;
}

// Function to remove a node from the network
void removeNode(Node* nodes, int* numNodes, char* ip) {
    for (int i = 0; i < *numNodes; i++) {
        if (strcmp(nodes[i].ip, ip) == 0) {
            for (int j = i; j < *numNodes - 1; j++) {
                nodes[j] = nodes[j + 1];
            }
            (*numNodes)--;
            break;
        }
    }
}

// Main function
int main() {
    Node nodes[100];
    int numNodes = 0;

    // Add nodes to the network
    addNode(nodes, &numNodes, "192.168.0.1", "00:00:00:00:00:01", '1', 100);
    addNode(nodes, &numNodes, "192.168.0.2", "00:00:00:00:00:02", '2', 200);
    addNode(nodes, &numNodes, "192.168.0.3", "00:00:00:00:00:03", '3', 300);

    // Print the network topology
    printTopology(nodes, numNodes);

    // Remove a node from the network
    removeNode(nodes, &numNodes, "192.168.0.3");

    // Print the updated network topology
    printTopology(nodes, numNodes);

    return 0;
}