//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINES 1000
#define MAX_LINE_LENGTH 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int connected_nodes[MAX_NODES];
    int num_connected_nodes;
} Node;

Node nodes[MAX_NODES];
int num_nodes;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_connected_nodes = 0;
    num_nodes++;
}

void add_connection(char* node1, char* node2) {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(node1, nodes[i].name) == 0) {
            for (j = 0; j < MAX_NODES; j++) {
                if (nodes[i].connected_nodes[j] == 0) {
                    nodes[i].connected_nodes[j] = num_nodes;
                    nodes[i].num_connected_nodes++;
                    break;
                }
            }
            break;
        }
    }
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(node2, nodes[i].name) == 0) {
            nodes[i].connected_nodes[nodes[i].num_connected_nodes] = num_nodes;
            nodes[i].num_connected_nodes++;
            break;
        }
    }
}

void print_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%s:\n", nodes[i].name);
        printf("  Connected nodes:");
        int j;
        for (j = 0; j < nodes[i].num_connected_nodes; j++) {
            printf(" %d", nodes[i].connected_nodes[j]);
        }
        printf("\n");
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char* token;
    int i;

    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");

    add_connection("Node 1", "Node 2");
    add_connection("Node 1", "Node 3");
    add_connection("Node 2", "Node 4");
    add_connection("Node 3", "Node 5");

    print_nodes();

    return 0;
}