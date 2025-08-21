//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 50

typedef struct Node {
    char name[MAX_NAME_LEN];
    int id;
    struct Node* connections[MAX_NODES];
    int connection_count;
} Node;

Node* create_node(const char* name, int id) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    strncpy(new_node->name, name, MAX_NAME_LEN - 1);
    new_node->name[MAX_NAME_LEN - 1] = '\0'; // Null-terminate
    new_node->id = id;
    new_node->connection_count = 0;

    return new_node;
}

void connect_nodes(Node* a, Node* b) {
    if (a->connection_count < MAX_NODES && b->connection_count < MAX_NODES) {
        a->connections[a->connection_count++] = b;
        b->connections[b->connection_count++] = a; // Bi-directional connection
    } else {
        printf("Error: Maximum connections reached for node %s or %s.\n", a->name, b->name);
    }
}

void display_topology(Node* nodes[], int node_count) {
    printf("Network Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node %d (%s) connections: ", nodes[i]->id, nodes[i]->name);
        for (int j = 0; j < nodes[i]->connection_count; j++) {
            if (j > 0) printf(", ");
            printf("%s", nodes[i]->connections[j]->name);
        }
        printf("\n");
    }
}

int main(void) {
    Node* nodes[MAX_NODES];
    int node_count = 0;

    // Create nodes
    nodes[node_count++] = create_node("Router", 1);
    nodes[node_count++] = create_node("Switch_A", 2);
    nodes[node_count++] = create_node("Switch_B", 3);
    nodes[node_count++] = create_node("Server_1", 4);
    nodes[node_count++] = create_node("Server_2", 5);

    // Connect nodes
    connect_nodes(nodes[0], nodes[1]); // Router - Switch_A
    connect_nodes(nodes[0], nodes[2]); // Router - Switch_B
    connect_nodes(nodes[1], nodes[3]); // Switch_A - Server_1
    connect_nodes(nodes[1], nodes[4]); // Switch_A - Server_2
    connect_nodes(nodes[2], nodes[4]); // Switch_B - Server_2

    // Display network topology
    display_topology(nodes, node_count);

    // Free allocated memory
    for (int i = 0; i < node_count; i++) {
        free(nodes[i]);
    }

    return 0;
}