//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_NODES];
    int connection_count;
} Node;

Node network[MAX_NODES];
int node_count = 0;

void add_node(const char *name) {
    if (node_count < MAX_NODES) {
        strncpy(network[node_count].name, name, MAX_NAME_LENGTH);
        network[node_count].connection_count = 0;
        node_count++;
    } else {
        printf("Maximum node limit reached.\n");
    }
}

void add_connection(const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;
    
    for (int i = 0; i < node_count; i++) {
        if (strcmp(network[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(network[i].name, name2) == 0) {
            index2 = i;
        }
    }
    
    if (index1 != -1 && index2 != -1) {
        network[index1].connections[network[index1].connection_count++] = index2;
        network[index2].connections[network[index2].connection_count++] = index1; // Bidirectional
    } else {
        printf("Unable to connect: One or both nodes not found.\n");
    }
}

void display_network() {
    printf("Network Topology:\n");
    for (int i = 0; i < node_count; i++) {
        printf("%s -> ", network[i].name);
        for (int j = 0; j < network[i].connection_count; j++) {
            printf("%s ", network[network[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    add_node("Router");
    add_node("Switch1");
    add_node("Switch2");
    add_node("Server1");
    add_node("Server2");

    add_connection("Router", "Switch1");
    add_connection("Router", "Switch2");
    add_connection("Switch1", "Server1");
    add_connection("Switch1", "Server2");
    add_connection("Switch2", "Server1");

    display_network();
    return 0;
}