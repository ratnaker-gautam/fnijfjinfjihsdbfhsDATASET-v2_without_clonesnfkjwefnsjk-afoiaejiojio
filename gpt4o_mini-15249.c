//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_NAME_LENGTH 20

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int id;
} Node;

typedef struct Edge {
    int from;
    int to;
} Edge;

typedef struct Network {
    Node nodes[MAX_NODES];
    Edge edges[MAX_NODES * (MAX_NODES - 1) / 2]; // Max number of edges in a complete graph
    int node_count;
    int edge_count;
} Network;

void initialize_network(Network *network) {
    network->node_count = 0;
    network->edge_count = 0;
}

int add_node(Network *network, const char *name) {
    if (network->node_count >= MAX_NODES) {
        printf("Cannot add more nodes: limit reached.\n");
        return -1;
    }
    
    strncpy(network->nodes[network->node_count].name, name, MAX_NAME_LENGTH);
    network->nodes[network->node_count].id = network->node_count;
    network->node_count++;
    return network->node_count - 1; // Return index of the new node
}

int add_edge(Network *network, int from, int to) {
    if (from >= network->node_count || to >= network->node_count) {
        printf("Error: One or both nodes do not exist.\n");
        return -1;
    }
    
    if (network->edge_count >= (MAX_NODES * (MAX_NODES - 1) / 2)) {
        printf("Cannot add more edges: limit reached.\n");
        return -1;
    }

    network->edges[network->edge_count].from = from;
    network->edges[network->edge_count].to = to;
    network->edge_count++;
    return network->edge_count - 1; // Return index of the new edge
}

void display_network(const Network *network) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < network->node_count; i++) {
        printf("Node %d: %s\n", network->nodes[i].id, network->nodes[i].name);
    }

    if (network->edge_count == 0) {
        printf("No connections.\n");
        return;
    }

    printf("Connections:\n");
    for (int i = 0; i < network->edge_count; i++) {
        printf("Node %d (%s) <--> Node %d (%s)\n",
               network->edges[i].from, network->nodes[network->edges[i].from].name,
               network->edges[i].to, network->nodes[network->edges[i].to].name);
    }
}

int main() {
    Network network;
    initialize_network(&network);

    int choice, from, to;
    char name[MAX_NAME_LENGTH];

    while (1) {
        printf("\nNetwork Topology Mapper\n");
        printf("1. Add Node\n");
        printf("2. Add Edge\n");
        printf("3. Display Network\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter node name: ");
                scanf("%s", name);
                add_node(&network, name);
                break;

            case 2:
                printf("Enter from node ID: ");
                scanf("%d", &from);
                printf("Enter to node ID: ");
                scanf("%d", &to);
                add_edge(&network, from, to);
                break;

            case 3:
                display_network(&network);
                break;

            case 4:
                printf("Exiting the program.\n");
                exit(0);

            default:
                printf("Invalid option, please try again.\n");
        }
    }
    return 0;
}