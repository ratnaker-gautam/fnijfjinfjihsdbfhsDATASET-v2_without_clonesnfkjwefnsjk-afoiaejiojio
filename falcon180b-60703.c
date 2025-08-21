//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_LINKS 10000

// Node structure
typedef struct {
    char name[20];
    int id;
} Node;

// Link structure
typedef struct {
    int source;
    int destination;
} Link;

// Function to add a node to the network
void addNode(Node *network, int count, char *name) {
    strcpy(network[count].name, name);
    network[count].id = count;
    count++;
}

// Function to add a link to the network
void addLink(Link *links, int count, int source, int destination) {
    links[count].source = source;
    links[count].destination = destination;
    count++;
}

// Function to print the network
void printNetwork(Node *network, int nodes, Link *links, int linksCount) {
    printf("Network:\n");
    for (int i = 0; i < nodes; i++) {
        printf("Node %d: %s\n", i, network[i].name);
    }
    printf("\nLinks:\n");
    for (int i = 0; i < linksCount; i++) {
        printf("Link %d: %d -> %d\n", i, links[i].source, links[i].destination);
    }
}

int main() {
    Node network[MAX_NODES];
    Link links[MAX_LINKS];
    int nodes = 0, linksCount = 0;

    // Add nodes
    addNode(network, nodes, "Node 1");
    addNode(network, nodes, "Node 2");
    addNode(network, nodes, "Node 3");
    addNode(network, nodes, "Node 4");

    // Add links
    addLink(links, linksCount, 0, 1);
    addLink(links, linksCount, 1, 2);
    addLink(links, linksCount, 2, 3);
    addLink(links, linksCount, 3, 0);

    // Print network
    printNetwork(network, nodes, links, linksCount);

    return 0;
}