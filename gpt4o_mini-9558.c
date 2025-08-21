//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_NODES 100
#define NAME_LENGTH 50

typedef struct Node {
    char name[NAME_LENGTH];
    struct Node* connections[MAX_NODES];
    int connection_count;
} Node;

Node* create_node(const char* name) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        perror("Failed to allocate memory for new node");
        exit(EXIT_FAILURE);
    }
    strncpy(new_node->name, name, NAME_LENGTH);
    new_node->connection_count = 0;
    return new_node;
}

void add_connection(Node* from_node, Node* to_node) {
    if (from_node->connection_count < MAX_NODES) {
        from_node->connections[from_node->connection_count++] = to_node;
    } else {
        printf("Max connections reached for node %s\n", from_node->name);
    }
}

void print_topology(Node* node, int depth) {
    printf("%*s- %s\n", depth * 2, "", node->name);
    for (int i = 0; i < node->connection_count; i++) {
        print_topology(node->connections[i], depth + 1);
    }
}

Node* find_node(Node* nodes[], int count, const char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(nodes[i]->name, name) == 0) {
            return nodes[i];
        }
    }
    return NULL;
}

int main() {
    Node* nodes[MAX_NODES];
    int node_count = 0;

    nodes[node_count++] = create_node("Router");
    nodes[node_count++] = create_node("Switch");
    nodes[node_count++] = create_node("Firewall");
    nodes[node_count++] = create_node("Server");
    nodes[node_count++] = create_node("Client1");
    nodes[node_count++] = create_node("Client2");

    add_connection(nodes[0], nodes[1]); // Router -> Switch
    add_connection(nodes[0], nodes[2]); // Router -> Firewall
    add_connection(nodes[1], nodes[3]); // Switch -> Server
    add_connection(nodes[1], nodes[4]); // Switch -> Client1
    add_connection(nodes[1], nodes[5]); // Switch -> Client2

    printf("Network Topology:\n");
    print_topology(nodes[0], 0);

    for (int i = 0; i < node_count; i++) {
        free(nodes[i]);
    }

    return 0;
}