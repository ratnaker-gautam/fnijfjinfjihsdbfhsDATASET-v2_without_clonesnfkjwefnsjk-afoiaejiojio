//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 100

typedef struct {
    char name[20];
    int id;
    int connected_nodes[MAX_CONNECTIONS];
    int no_of_connections;
} Node;

Node nodes[MAX_NODES];
int no_of_nodes = 0;

void add_node(char* name, int id) {
    Node new_node;
    strcpy(new_node.name, name);
    new_node.id = id;
    new_node.no_of_connections = 0;
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        new_node.connected_nodes[i] = -1;
    }
    nodes[no_of_nodes] = new_node;
    no_of_nodes++;
}

void add_connection(int node1_id, int node2_id) {
    for (int i = 0; i < no_of_nodes; i++) {
        if (nodes[i].id == node1_id) {
            for (int j = 0; j < MAX_CONNECTIONS; j++) {
                if (nodes[i].connected_nodes[j] == -1) {
                    nodes[i].connected_nodes[j] = node2_id;
                    nodes[i].no_of_connections++;
                    return;
                }
            }
        }
    }
}

void print_network_topology() {
    for (int i = 0; i < no_of_nodes; i++) {
        printf("Node %s (%d) is connected to: ", nodes[i].name, nodes[i].id);
        for (int j = 0; j < nodes[i].no_of_connections; j++) {
            printf("%d ", nodes[i].connected_nodes[j]);
        }
        printf("\n");
    }
}

int main() {
    add_node("Node 1", 1);
    add_node("Node 2", 2);
    add_node("Node 3", 3);
    add_node("Node 4", 4);
    add_node("Node 5", 5);

    add_connection(1, 2);
    add_connection(2, 3);
    add_connection(3, 4);
    add_connection(4, 5);

    print_network_topology();

    return 0;
}