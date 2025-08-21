//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_CONNECTIONS 10

typedef struct Node {
    char name[20];
    int connections[MAX_CONNECTIONS];
    int connection_count;
} Node;

Node network[MAX_NODES];
int node_count = 0;

void add_node(const char *name) {
    if (node_count >= MAX_NODES) {
        printf("Whoa there! Even the internet can’t handle that many nodes!\n");
        return;
    }
    strcpy(network[node_count].name, name);
    network[node_count].connection_count = 0;
    node_count++;
    printf("Node '%s' added to the network. It’s practically alive!\n", name);
}

void connect_nodes(const char *name1, const char *name2) {
    int node1_index = -1, node2_index = -1;

    for (int i = 0; i < node_count; i++) {
        if (strcmp(network[i].name, name1) == 0) node1_index = i;
        if (strcmp(network[i].name, name2) == 0) node2_index = i;
    }

    if (node1_index == -1 || node2_index == -1) {
        printf("Oops! Can't connect the nodes. One or both of the nodes don’t exist, like that sock you lost in the wash!\n");
        return;
    }

    if (network[node1_index].connection_count >= MAX_CONNECTIONS || 
        network[node2_index].connection_count >= MAX_CONNECTIONS) {
        printf("Oh dear! Maximum connections reached for one of the nodes. It’s not a social network, it’s a connection crisis!\n");
        return;
    }

    network[node1_index].connections[network[node1_index].connection_count++] = node2_index;
    network[node2_index].connections[network[node2_index].connection_count++] = node1_index;
    
    printf("Connected '%s' and '%s'. Now they can gossip about all the data they share!\n", name1, name2);
}

void show_network() {
    printf("\n--- Current Network Topology ---\n");
    for (int i = 0; i < node_count; i++) {
        printf("Node: %s\n", network[i].name);
        printf("Connections: ");
        for (int j = 0; j < network[i].connection_count; j++) {
            printf("%s ", network[network[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Wacky Network Topology Mapper!\n");
    printf("Prepare yourself for node-adding, connection-making fun!\n");

    add_node("Router1");
    add_node("Switch1");
    add_node("Laptop1");
    add_node("Server1");
    add_node("Printer1");

    connect_nodes("Router1", "Switch1");
    connect_nodes("Switch1", "Laptop1");
    connect_nodes("Switch1", "Server1");
    connect_nodes("Laptop1", "Printer1");
    connect_nodes("Router1", "Printer1"); // printers need love too!

    show_network();

    printf("\nAnd there you have it, a functioning network with eccentric nodes!\n");
    printf("But remember, with great networking power comes great responsibility… and potential outages.\n");
    
    return 0;
}