//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* children[MAX_NODES];
    int child_count;
} Node;

// Function to create a new node
Node* create_node(const char* name) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strncpy(new_node->name, name, MAX_NAME_LENGTH);
    new_node->child_count = 0;
    return new_node;
}

// Function to add a child node
void add_child(Node* parent, Node* child) {
    if (parent->child_count < MAX_NODES) {
        parent->children[parent->child_count++] = child;
    } else {
        fprintf(stderr, "Maximum child nodes limit reached for %s\n", parent->name);
    }
}

// Function to display the network topology
void display_topology(Node* node, int level) {
    if (node == NULL) return;

    // Indentation for the current level
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("- %s\n", node->name);
    
    // Recursively display the children
    for (int i = 0; i < node->child_count; i++) {
        display_topology(node->children[i], level + 1);
    }
}

// Function to free the allocated memory for the network
void free_network(Node* node) {
    if (node == NULL) return;
    
    for (int i = 0; i < node->child_count; i++) {
        free_network(node->children[i]);
    }
    free(node);
}

// Application entry point
int main() {
    // Creating the network topology
    Node* root = create_node("Root Node");
    
    Node* switch1 = create_node("Switch 1");
    Node* switch2 = create_node("Switch 2");
    
    Node* server1 = create_node("Server 1");
    Node* server2 = create_node("Server 2");
    Node* server3 = create_node("Server 3");
    
    Node* pc1 = create_node("PC 1");
    Node* pc2 = create_node("PC 2");
    
    // Building the structure
    add_child(root, switch1);
    add_child(root, switch2);
    
    add_child(switch1, server1);
    add_child(switch1, server2);
    
    add_child(switch2, pc1);
    add_child(switch2, pc2);
    add_child(switch2, server3);

    // Displaying the topology
    printf("Network Topology:\n");
    display_topology(root, 0);

    // Freeing memory
    free_network(root);
    
    return 0;
}