//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 20
#define MAX_NAME_LENGTH 30

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int connections[MAX_NODES];
    int connection_count;
} Node;

typedef struct Kingdom {
    Node nodes[MAX_NODES];
    int node_count;
} Kingdom;

// Function prototypes
void initialize_kingdom(Kingdom *k);
void add_node(Kingdom *k, const char *name);
void connect_nodes(Kingdom *k, const char *name1, const char *name2);
void display_topology(const Kingdom *k);
void display_node_connections(const Kingdom *k, const char *name);

int main() {
    Kingdom myKingdom;
    initialize_kingdom(&myKingdom);

    add_node(&myKingdom, "Castle of Light");
    add_node(&myKingdom, "Dark Forest");
    add_node(&myKingdom, "Mountain of Shadows");
    add_node(&myKingdom, "Market Square");
    add_node(&myKingdom, "Mystic Lake");

    connect_nodes(&myKingdom, "Castle of Light", "Market Square");
    connect_nodes(&myKingdom, "Market Square", "Dark Forest");
    connect_nodes(&myKingdom, "Castle of Light", "Mountain of Shadows");
    connect_nodes(&myKingdom, "Mountain of Shadows", "Mystic Lake");
    connect_nodes(&myKingdom, "Dark Forest", "Mystic Lake");

    display_topology(&myKingdom);
    display_node_connections(&myKingdom, "Castle of Light");
    display_node_connections(&myKingdom, "Dark Forest");

    return 0;
}

void initialize_kingdom(Kingdom *k) {
    k->node_count = 0;
}

void add_node(Kingdom *k, const char *name) {
    if (k->node_count < MAX_NODES) {
        strncpy(k->nodes[k->node_count].name, name, MAX_NAME_LENGTH);
        k->nodes[k->node_count].connection_count = 0;
        k->node_count++;
        printf("The node '%s' has been added to the kingdom!\n", name);
    } else {
        printf("The kingdom's limits have been reached! No more nodes can be added.\n");
    }
}

void connect_nodes(Kingdom *k, const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < k->node_count; i++) {
        if (strcmp(k->nodes[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(k->nodes[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 != -1 && index2 != -1) {
        k->nodes[index1].connections[k->nodes[index1].connection_count++] = index2;
        k->nodes[index2].connections[k->nodes[index2].connection_count++] = index1;
        printf("A bond has been forged between '%s' and '%s'!\n", name1, name2);
    } else {
        printf("One or both of the nodes do not exist in the kingdom.\n");
    }
}

void display_topology(const Kingdom *k) {
    printf("\nThe topology of the kingdom is as follows:\n");
    for (int i = 0; i < k->node_count; i++) {
        printf("Node: %s has connections to: ", k->nodes[i].name);
        for (int j = 0; j < k->nodes[i].connection_count; j++) {
            printf("%s ", k->nodes[k->nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

void display_node_connections(const Kingdom *k, const char *name) {
    for (int i = 0; i < k->node_count; i++) {
        if (strcmp(k->nodes[i].name, name) == 0) {
            printf("\nConnections for node '%s':\n", name);
            for (int j = 0; j < k->nodes[i].connection_count; j++) {
                printf("- %s\n", k->nodes[k->nodes[i].connections[j]].name);
            }
            return;
        }
    }
    printf("Node '%s' does not exist in the kingdom.\n", name);
}