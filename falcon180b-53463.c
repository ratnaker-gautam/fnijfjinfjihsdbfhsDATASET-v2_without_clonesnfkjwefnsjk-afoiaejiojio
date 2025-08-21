//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_LABEL_LENGTH 50

typedef struct {
    char label[MAX_LABEL_LENGTH];
    int index;
} Node;

typedef struct {
    int source;
    int destination;
    int weight;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char *label) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].label, label) == 0) {
            printf("Error: Node label already exists.\n");
            return;
        }
    }
    strcpy(nodes[num_nodes].label, label);
    nodes[num_nodes].index = num_nodes;
    num_nodes++;
}

void add_link(int source, int destination, int weight) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }
    if (source < 0 || source >= num_nodes || destination < 0 || destination >= num_nodes) {
        printf("Error: Invalid node index.\n");
        return;
    }
    links[num_links].source = source;
    links[num_links].destination = destination;
    links[num_links].weight = weight;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].label);
    }
}

void print_links() {
    printf("\nLinks:\n");
    int i;
    for (i = 0; i < num_links; i++) {
        printf("%d -> %d (%d)\n", links[i].source, links[i].destination, links[i].weight);
    }
}

int main() {
    add_node("Node A");
    add_node("Node B");
    add_node("Node C");
    add_node("Node D");
    add_link(0, 1, 10);
    add_link(1, 2, 20);
    add_link(2, 3, 30);
    print_nodes();
    print_links();
    return 0;
}