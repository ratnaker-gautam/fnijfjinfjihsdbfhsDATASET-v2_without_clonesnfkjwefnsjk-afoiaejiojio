//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct {
    char name[20];
    int id;
    int degree;
    int *neighbors;
} Node;

typedef struct {
    int src;
    int dest;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].degree = 0;
    nodes[num_nodes].neighbors = NULL;
    num_nodes++;
}

int get_node_id(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    add_node(name);
    return num_nodes - 1;
}

void add_link(int src, int dest) {
    links[num_links].src = src;
    links[num_links].dest = dest;
    num_links++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%d %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("%d -> %d\n", links[i].src, links[i].dest);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_link(0, 1);
    add_link(1, 2);
    print_nodes();
    print_links();
    return 0;
}