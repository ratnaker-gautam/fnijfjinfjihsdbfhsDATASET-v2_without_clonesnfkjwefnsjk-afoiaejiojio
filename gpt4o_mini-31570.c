//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NODES 100
#define MAX_CONNECTIONS 10

typedef struct {
    char name[50];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

Node nodes[MAX_NODES];
int node_count = 0;

void add_node(const char* name) {
    if (node_count < MAX_NODES) {
        strcpy(nodes[node_count].name, name);
        nodes[node_count].connection_count = 0;
        node_count++;
    } else {
        printf("Error: Maximum node limit reached.\n");
    }
}

void connect_nodes(const char* name1, const char* name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < node_count; i++) {
        if (strcmp(nodes[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(nodes[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 == -1 || index2 == -1) {
        printf("Error: One or both nodes not found.\n");
        return;
    }

    if (nodes[index1].connection_count < MAX_CONNECTIONS && 
        nodes[index2].connection_count < MAX_CONNECTIONS) {
        nodes[index1].connections[nodes[index1].connection_count++] = index2;
        nodes[index2].connections[nodes[index2].connection_count++] = index1;
    } else {
        printf("Error: Connection limit reached for one of the nodes.\n");
    }
}

void display_topology() {
    printf("Network Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node: %s\n", nodes[i].name);
        printf("Connected to: ");
        for (int j = 0; j < nodes[i].connection_count; j++) {
            printf("%s ", nodes[nodes[i].connections[j]].name);
        }
        printf("\n\n");
    }
}

int main() {
    // Sample topology creation
    add_node("Router1");
    add_node("Switch1");
    add_node("PC1");
    add_node("PC2");
    add_node("Server1");

    connect_nodes("Router1", "Switch1");
    connect_nodes("Switch1", "PC1");
    connect_nodes("Switch1", "PC2");
    connect_nodes("Router1", "Server1");

    // Display network topology
    display_topology();

    // Get user input to modify topology
    char node_name[50];
    while (1) {
        printf("Enter a node name to add or 'exit' to quit: ");
        scanf("%s", node_name);
        if (strcmp(node_name, "exit") == 0) {
            break;
        }
        add_node(node_name);
    }

    // Show the final topology
    display_topology();
    return 0;
}