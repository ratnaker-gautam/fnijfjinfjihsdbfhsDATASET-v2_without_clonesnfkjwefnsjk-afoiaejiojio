//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

// Structure to represent a node in the network
typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* next;
} Node;

// Structure to represent a network
typedef struct Network {
    Node* adjList[MAX_NODES];
    int nodeCount;
} Network;

// Function to initialize the network
void initNetwork(Network* network) {
    network->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        network->adjList[i] = NULL;
    }
}

// Function to create a new node
Node* createNode(const char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;
    return newNode;
}

// Function to add a new node to the network
void addNode(Network* network, const char* name) {
    if (network->nodeCount >= MAX_NODES) {
        printf("Maximum node limit reached!\n");
        return;
    }
    network->adjList[network->nodeCount++] = createNode(name);
    printf("Node '%s' added to the network.\n", name);
}

// Function to create a connection between two nodes
void connectNodes(Network* network, const char* name1, const char* name2) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    // Finding nodes
    for (int i = 0; i < network->nodeCount; i++) {
        if (strcmp(network->adjList[i]->name, name1) == 0) {
            node1 = network->adjList[i];
        }
        if (strcmp(network->adjList[i]->name, name2) == 0) {
            node2 = network->adjList[i];
        }
    }

    if (node1 == NULL || node2 == NULL) {
        printf("One or both nodes not found!\n");
        return;
    }

    // Connect node1 to node2
    Node* newConnection = createNode(name2);
    newConnection->next = node1->next;
    node1->next = newConnection;

    // Connect node2 to node1 (bi-directional connection)
    newConnection = createNode(name1);
    newConnection->next = node2->next;
    node2->next = newConnection;

    printf("Connected '%s' to '%s'.\n", name1, name2);
}

// Function to display the network topology
void displayTopology(Network* network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->nodeCount; i++) {
        Node* current = network->adjList[i];
        printf("%s -> ", current->name);
        Node* temp = current->next;
        while (temp != NULL) {
            printf("%s ", temp->name);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Main function to demonstrate network topology mapper
int main() {
    Network network;
    initNetwork(&network);

    // Adding nodes
    addNode(&network, "Router1");
    addNode(&network, "Switch1");
    addNode(&network, "PC1");
    addNode(&network, "PC2");

    // Connecting nodes
    connectNodes(&network, "Router1", "Switch1");
    connectNodes(&network, "Switch1", "PC1");
    connectNodes(&network, "Switch1", "PC2");

    // Display the topology
    displayTopology(&network);

    // Free allocated memory
    for (int i = 0; i < network.nodeCount; i++) {
        Node* current = network.adjList[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }

    return 0;
}