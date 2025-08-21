//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100

typedef struct {
    int id;
    char name[20];
    int num_connections;
    int *connected_nodes;
} Node;

typedef struct {
    int num_nodes;
    Node nodes[MAX_NODES];
} Network;

int create_node(Node *node, int id, char *name) {
    node->id = id;
    strncpy(node->name, name, 20);
    node->num_connections = 0;
    node->connected_nodes = NULL;
    return 1;
}

int add_connection(Node *node1, Node *node2) {
    if (node1->num_connections >= MAX_NODES) {
        printf("Error: Node %d has reached maximum number of connections\n", node1->id);
        return 0;
    }
    node1->connected_nodes = realloc(node1->connected_nodes, sizeof(int) * (node1->num_connections + 1));
    node1->connected_nodes[node1->num_connections++] = node2->id;
    return 1;
}

int create_network(Network *network) {
    network->num_nodes = 0;
    return 1;
}

int add_node(Network *network, Node *node) {
    if (network->num_nodes >= MAX_NODES) {
        printf("Error: Network has reached maximum number of nodes\n");
        return 0;
    }
    network->nodes[network->num_nodes++] = *node;
    return 1;
}

int main() {
    Network network;
    create_network(&network);

    Node node1, node2, node3;
    create_node(&node1, 1, "Node 1");
    create_node(&node2, 2, "Node 2");
    create_node(&node3, 3, "Node 3");

    add_node(&network, &node1);
    add_node(&network, &node2);
    add_node(&network, &node3);

    add_connection(&node1, &node2);
    add_connection(&node2, &node3);

    int i, j;
    for (i = 0; i < network.num_nodes; i++) {
        printf("Node %d: %s\n", network.nodes[i].id, network.nodes[i].name);
        for (j = 0; j < network.nodes[i].num_connections; j++) {
            printf("\tConnected to Node %d\n", network.nodes[i].connected_nodes[j]);
        }
    }

    return 0;
}