//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 100
#define MAX_CHAR 100

typedef struct {
    char name[MAX_CHAR];
    int id;
    int degree;
    int *adjacent_nodes;
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    Node *new_node = &nodes[num_nodes];
    strcpy(new_node->name, name);
    new_node->id = num_nodes;
    new_node->degree = 0;
    new_node->adjacent_nodes = NULL;
    num_nodes++;
}

int find_node(char *name) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_link(int from, int to, int weight) {
    Link *new_link = &links[num_links];
    new_link->from = from;
    new_link->to = to;
    new_link->weight = weight;
    num_links++;
}

void print_node(Node node) {
    printf("Name: %s\n", node.name);
    printf("ID: %d\n", node.id);
    printf("Degree: %d\n", node.degree);
    printf("Adjacent Nodes: ");
    if (node.adjacent_nodes == NULL) {
        printf("None\n");
    } else {
        int i;
        for (i = 0; i < node.degree; i++) {
            printf("%d ", node.adjacent_nodes[i]);
        }
        printf("\n");
    }
}

void print_link(Link link) {
    printf("From: %d\n", link.from);
    printf("To: %d\n", link.to);
    printf("Weight: %d\n", link.weight);
}

void print_network_topology() {
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", i);
        print_node(nodes[i]);
    }
    for (i = 0; i < num_links; i++) {
        printf("Link %d:\n", i);
        print_link(links[i]);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_link(0, 1, 5);
    add_link(0, 2, 3);
    add_link(1, 2, 2);
    print_network_topology();
    return 0;
}