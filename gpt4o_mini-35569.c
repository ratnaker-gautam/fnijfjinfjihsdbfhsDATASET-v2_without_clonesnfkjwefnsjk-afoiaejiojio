//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100

typedef struct Node {
    int id;
    char name[20];
    int connections[MAX_NODES];
    int connection_count;
} Node;

Node nodes[MAX_NODES];
int node_count = 0;

void add_node(const char *name) {
    if (node_count >= MAX_NODES) {
        printf("Maximum node limit reached.\n");
        return;
    }
    Node new_node;
    new_node.id = node_count;
    strncpy(new_node.name, name, sizeof(new_node.name) - 1);
    new_node.name[sizeof(new_node.name) - 1] = '\0';
    new_node.connection_count = 0;
    nodes[node_count++] = new_node;
    printf("Node '%s' added with ID %d.\n", name, new_node.id);
}

void connect_nodes(int id1, int id2) {
    if (id1 >= node_count || id2 >= node_count) {
        printf("Invalid node IDs. Cannot connect.\n");
        return;
    }
    
    nodes[id1].connections[nodes[id1].connection_count++] = id2;
    nodes[id2].connections[nodes[id2].connection_count++] = id1; // Assuming bidirectional
    printf("Connected Node %d (%s) to Node %d (%s).\n", id1, nodes[id1].name, id2, nodes[id2].name);
}

void print_topology() {
    printf("\n--- Network Topology ---\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node %d (%s): ", nodes[i].id, nodes[i].name);
        for (int j = 0; j < nodes[i].connection_count; j++) {
            printf("%d (%s) ", nodes[nodes[i].connections[j]].id, nodes[nodes[i].connections[j]].name);
        }
        printf("\n");
    }
    printf("------------------------\n");
}

int main() {
    add_node("Router");
    add_node("Switch");
    add_node("Server1");
    add_node("Server2");
    add_node("PC1");
    add_node("PC2");

    connect_nodes(0, 1); // Router <-> Switch
    connect_nodes(1, 2); // Switch <-> Server1
    connect_nodes(1, 3); // Switch <-> Server2
    connect_nodes(1, 4); // Switch <-> PC1
    connect_nodes(1, 5); // Switch <-> PC2
    
    print_topology();
    
    return 0;
}