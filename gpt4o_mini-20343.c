//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_NODES];
    int connection_count;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
} Network;

void initialize_network(Network* network) {
    network->node_count = 0;
}

void add_node(Network* network, const char* name) {
    if(network->node_count >= MAX_NODES) {
        printf("Maximum nodes limit reached!\n");
        return;
    }
    strcpy(network->nodes[network->node_count].name, name);
    network->nodes[network->node_count].connection_count = 0;
    network->node_count++;
}

int find_node_index(Network* network, const char* name) {
    for(int i = 0; i < network->node_count; i++) {
        if(strcmp(network->nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void connect_nodes(Network* network, const char* name1, const char* name2) {
    int index1 = find_node_index(network, name1);
    int index2 = find_node_index(network, name2);

    if(index1 == -1 || index2 == -1) {
        printf("One or both nodes not found!\n");
        return;
    }

    network->nodes[index1].connections[network->nodes[index1].connection_count++] = index2;
    network->nodes[index2].connections[network->nodes[index2].connection_count++] = index1; // For undirected graph
}

void display_network(Network* network) {
    for(int i = 0; i < network->node_count; i++) {
        printf("Node %s is connected to: ", network->nodes[i].name);
        for(int j = 0; j < network->nodes[i].connection_count; j++) {
            printf("%s ", network->nodes[network->nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

void delete_node(Network* network, const char* name) {
    int index = find_node_index(network, name);
    if(index == -1) {
        printf("Node not found!\n");
        return;
    }

    // Remove connections related to the node being deleted
    for(int i = 0; i < network->node_count; i++) {
        for(int j = 0; j < network->nodes[i].connection_count; j++) {
            if(network->nodes[i].connections[j] == index) {
                network->nodes[i].connections[j] = network->nodes[i].connections[--network->nodes[i].connection_count];
                break;
            }
        }
    }

    // Shift nodes left to remove deleted node
    for(int i = index; i < network->node_count - 1; i++) {
        network->nodes[i] = network->nodes[i + 1];
    }
    network->node_count--;
}

int main() {
    Network network;
    initialize_network(&network);

    add_node(&network, "NodeA");
    add_node(&network, "NodeB");
    add_node(&network, "NodeC");

    connect_nodes(&network, "NodeA", "NodeB");
    connect_nodes(&network, "NodeA", "NodeC");

    printf("Initial Network Connections:\n");
    display_network(&network);

    delete_node(&network, "NodeB");
    
    printf("\nNetwork Connections After Deleting NodeB:\n");
    display_network(&network);

    return 0;
}