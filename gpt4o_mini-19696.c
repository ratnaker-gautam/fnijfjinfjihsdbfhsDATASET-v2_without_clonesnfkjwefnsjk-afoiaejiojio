//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node *connections[MAX_NODES];
    int connection_count;
} Node;

Node* create_node(const char* name) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(new_node->name, name, MAX_NAME_LENGTH - 1);
    new_node->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    new_node->connection_count = 0;
    return new_node;
}

void connect_nodes(Node* node1, Node* node2) {
    if (node1->connection_count < MAX_NODES && node2->connection_count < MAX_NODES) {
        node1->connections[node1->connection_count++] = node2;
        node2->connections[node2->connection_count++] = node1; // bidirectional connection
    } else {
        printf("Connection limit reached for one of the nodes.\n");
    }
}

void display_topology(Node* nodes[], int node_count) {
    printf("Network Topology:\n");
    for (int i = 0; i < node_count; i++) {
        Node* node = nodes[i];
        printf("Node: %s -> Connected to: ", node->name);
        for (int j = 0; j < node->connection_count; j++) {
            printf("%s", node->connections[j]->name);
            if (j < node->connection_count - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

void free_nodes(Node* nodes[], int node_count) {
    for (int i = 0; i < node_count; i++) {
        free(nodes[i]);
    }
}

int main() {
    Node* nodes[MAX_NODES];
    int node_count = 0;

    nodes[node_count++] = create_node("Router");
    nodes[node_count++] = create_node("Switch");
    nodes[node_count++] = create_node("Server1");
    nodes[node_count++] = create_node("Server2");
    nodes[node_count++] = create_node("Client1");
    nodes[node_count++] = create_node("Client2");

    connect_nodes(nodes[0], nodes[1]);  // Router <-> Switch
    connect_nodes(nodes[1], nodes[2]);  // Switch <-> Server1
    connect_nodes(nodes[1], nodes[3]);  // Switch <-> Server2
    connect_nodes(nodes[1], nodes[4]);  // Switch <-> Client1
    connect_nodes(nodes[1], nodes[5]);  // Switch <-> Client2

    display_topology(nodes, node_count);

    free_nodes(nodes, node_count);
    return 0;
}