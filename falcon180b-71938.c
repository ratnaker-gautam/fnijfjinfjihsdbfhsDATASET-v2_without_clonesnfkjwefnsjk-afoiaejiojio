//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct {
    char name[20];
    int id;
    int links[MAX_LINKS];
    int num_links;
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Link;

int num_nodes = 0;
Node nodes[MAX_NODES];
int num_links = 0;
Link links[MAX_LINKS];

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Too many nodes.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].num_links = 0;
    num_nodes++;
}

void add_link(int from, int to, int weight) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Too many links.\n");
        exit(1);
    }
    links[num_links].from = from;
    links[num_links].to = to;
    links[num_links].weight = weight;
    num_links++;
}

void print_links(int id) {
    printf("Links for node %s:\n", nodes[id].name);
    for (int i = 0; i < nodes[id].num_links; i++) {
        printf("%d -> %d (%d)\n", id, nodes[links[i].to].id, links[i].weight);
    }
}

int main() {
    // Example usage
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");
    add_link(0, 1, 10);
    add_link(0, 2, 20);
    add_link(1, 3, 30);
    add_link(2, 4, 40);
    add_link(3, 4, 50);
    add_link(4, 5, 60);
    add_link(5, 0, 70);
    print_links(0);
    return 0;
}