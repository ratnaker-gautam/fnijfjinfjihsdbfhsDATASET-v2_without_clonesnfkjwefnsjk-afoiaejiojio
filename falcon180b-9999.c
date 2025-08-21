//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct node {
    char name[20];
    int id;
    struct node *links[MAX_LINKS];
} Node;

void add_link(Node *node1, Node *node2) {
    int i = 0;
    while (node1->links[i]!= NULL && i < MAX_LINKS) {
        i++;
    }
    node1->links[i] = node2;
}

void print_links(Node *node) {
    int i = 0;
    while (node->links[i]!= NULL && i < MAX_LINKS) {
        printf(" -> %s (%d)\n", node->links[i]->name, node->links[i]->id);
        i++;
    }
}

int main() {
    Node nodes[MAX_NODES];
    int num_nodes = 0;

    Node *node1 = &nodes[num_nodes++];
    strcpy(node1->name, "Holmes");
    node1->id = 1;

    Node *node2 = &nodes[num_nodes++];
    strcpy(node2->name, "Watson");
    node2->id = 2;

    Node *node3 = &nodes[num_nodes++];
    strcpy(node3->name, "Lestrade");
    node3->id = 3;

    add_link(node1, node2);
    add_link(node1, node3);

    printf("Network Topology:\n");
    printf("Node: %s (%d)\n", node1->name, node1->id);
    print_links(node1);

    return 0;
}