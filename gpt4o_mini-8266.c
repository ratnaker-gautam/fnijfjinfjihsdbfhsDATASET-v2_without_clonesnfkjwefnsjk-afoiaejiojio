//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
    int adjacent[MAX_NODES];
    int adj_count;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
} Network;

void init_network(Network *network) {
    network->node_count = 0;
}

int add_node(Network *network, const char *name) {
    if (network->node_count >= MAX_NODES) {
        return -1;
    }
    Node *new_node = &network->nodes[network->node_count++];
    strncpy(new_node->name, name, MAX_NAME_LEN);
    new_node->id = network->node_count - 1;
    new_node->adj_count = 0;
    return new_node->id;
}

void add_edge(Network *network, int src_id, int dest_id) {
    if (src_id < network->node_count && dest_id < network->node_count) {
        network->nodes[src_id].adjacent[network->nodes[src_id].adj_count++] = dest_id;
        network->nodes[dest_id].adjacent[network->nodes[dest_id].adj_count++] = src_id;  // Assuming undirected graph
    }
}

void display_network(const Network *network) {
    printf("Network Topology:\n");
    for (int i = 0; i < network->node_count; i++) {
        printf("Node %s (ID: %d): ", network->nodes[i].name, network->nodes[i].id);
        for (int j = 0; j < network->nodes[i].adj_count; j++) {
            printf("%s ", network->nodes[network->nodes[i].adjacent[j]].name);
        }
        printf("\n");
    }
}

void free_network(Network *network) {
    // No dynamic memory is allocated in this example, so nothing special to do
}

int main() {
    Network network;
    init_network(&network);
    
    // Adding nodes
    int id1 = add_node(&network, "Router1");
    int id2 = add_node(&network, "Switch1");
    int id3 = add_node(&network, "PC1");
    int id4 = add_node(&network, "Server1");

    // Adding edges
    add_edge(&network, id1, id2);
    add_edge(&network, id2, id3);
    add_edge(&network, id1, id4);

    // Displaying the network topology
    display_network(&network);
    
    // Clean up
    free_network(&network);

    return 0;
}