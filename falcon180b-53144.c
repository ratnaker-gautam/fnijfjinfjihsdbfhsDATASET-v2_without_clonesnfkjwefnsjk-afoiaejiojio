//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct {
    int id;
    char name[30];
} Node;

typedef struct {
    int from;
    int to;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(int id, char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }

    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);

    num_nodes++;
}

void add_link(int from, int to) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }

    links[num_links].from = from;
    links[num_links].to = to;

    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("ID: %d Name: %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links() {
    printf("Links:\n");
    for (int i = 0; i < num_links; i++) {
        printf("From %d to %d\n", links[i].from, links[i].to);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");

    add_link(1, 2);
    add_link(2, 3);

    print_nodes();
    print_links();

    return 0;
}