//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct node {
    int id;
    char name[20];
    struct node *links[MAX_LINKS];
    int num_links;
} Node;

typedef struct {
    int num_nodes;
    Node nodes[MAX_NODES];
} Network;

void add_node(Network *net, int id, char *name) {
    Node *node = &net->nodes[id];
    node->id = id;
    strcpy(node->name, name);
    node->num_links = 0;
}

void add_link(Network *net, int src_id, int dest_id) {
    Node *src_node = &net->nodes[src_id];
    Node *dest_node = &net->nodes[dest_id];
    src_node->links[src_node->num_links++] = dest_node;
    dest_node->links[dest_node->num_links++] = src_node;
}

void print_network(Network *net) {
    printf("Network:\n");
    for (int i = 0; i < net->num_nodes; i++) {
        Node *node = &net->nodes[i];
        printf("Node %d: %s\n", node->id, node->name);
        for (int j = 0; j < node->num_links; j++) {
            printf("\tLinked to node %d\n", node->links[j]->id);
        }
    }
}

int main() {
    Network net;
    net.num_nodes = 0;
    add_node(&net, 1, "Node 1");
    add_node(&net, 2, "Node 2");
    add_node(&net, 3, "Node 3");
    add_node(&net, 4, "Node 4");
    add_node(&net, 5, "Node 5");
    add_link(&net, 1, 2);
    add_link(&net, 2, 3);
    add_link(&net, 3, 4);
    add_link(&net, 4, 5);
    add_link(&net, 5, 1);
    print_network(&net);
    return 0;
}