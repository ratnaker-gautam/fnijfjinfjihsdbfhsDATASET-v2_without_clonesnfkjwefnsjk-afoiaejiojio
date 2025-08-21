//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

// Constants
#define MAX_NODES 100
#define MAX_LINKS 1000
#define MAX_NAME_LEN 100

// Types
typedef struct node_t {
    char name[MAX_NAME_LEN];
    int num_links;
    struct link_t *links[MAX_LINKS];
} node_t;

typedef struct link_t {
    char name[MAX_NAME_LEN];
    node_t *node1;
    node_t *node2;
    int weight;
} link_t;

typedef struct topology_t {
    int num_nodes;
    node_t *nodes[MAX_NODES];
    int num_links;
    link_t *links[MAX_LINKS];
} topology_t;

// Functions
int init_topology(topology_t *topology);
int add_node(topology_t *topology, node_t *node);
int add_link(topology_t *topology, link_t *link);
int print_topology(topology_t *topology);
int free_topology(topology_t *topology);

// Main
int main() {
    // Initialize topology
    topology_t topology;
    if (init_topology(&topology) != 0) {
        fprintf(stderr, "Error initializing topology\n");
        return 1;
    }

    // Add nodes
    node_t node1;
    strcpy(node1.name, "Node 1");
    if (add_node(&topology, &node1) != 0) {
        fprintf(stderr, "Error adding node 1\n");
        return 1;
    }

    node_t node2;
    strcpy(node2.name, "Node 2");
    if (add_node(&topology, &node2) != 0) {
        fprintf(stderr, "Error adding node 2\n");
        return 1;
    }

    node_t node3;
    strcpy(node3.name, "Node 3");
    if (add_node(&topology, &node3) != 0) {
        fprintf(stderr, "Error adding node 3\n");
        return 1;
    }

    // Add links
    link_t link1;
    strcpy(link1.name, "Link 1");
    link1.node1 = &node1;
    link1.node2 = &node2;
    link1.weight = 10;
    if (add_link(&topology, &link1) != 0) {
        fprintf(stderr, "Error adding link 1\n");
        return 1;
    }

    link_t link2;
    strcpy(link2.name, "Link 2");
    link2.node1 = &node2;
    link2.node2 = &node3;
    link2.weight = 20;
    if (add_link(&topology, &link2) != 0) {
        fprintf(stderr, "Error adding link 2\n");
        return 1;
    }

    link_t link3;
    strcpy(link3.name, "Link 3");
    link3.node1 = &node1;
    link3.node2 = &node3;
    link3.weight = 30;
    if (add_link(&topology, &link3) != 0) {
        fprintf(stderr, "Error adding link 3\n");
        return 1;
    }

    // Print topology
    if (print_topology(&topology) != 0) {
        fprintf(stderr, "Error printing topology\n");
        return 1;
    }

    // Free topology
    if (free_topology(&topology) != 0) {
        fprintf(stderr, "Error freeing topology\n");
        return 1;
    }

    return 0;
}

// Functions
int init_topology(topology_t *topology) {
    topology->num_nodes = 0;
    topology->num_links = 0;
    return 0;
}

int add_node(topology_t *topology, node_t *node) {
    if (topology->num_nodes >= MAX_NODES) {
        return -1;
    }

    topology->nodes[topology->num_nodes] = node;
    topology->num_nodes++;
    return 0;
}

int add_link(topology_t *topology, link_t *link) {
    if (topology->num_links >= MAX_LINKS) {
        return -1;
    }

    topology->links[topology->num_links] = link;
    topology->num_links++;
    return 0;
}

int print_topology(topology_t *topology) {
    printf("Nodes:\n");
    for (int i = 0; i < topology->num_nodes; i++) {
        printf("    %s\n", topology->nodes[i]->name);
    }

    printf("Links:\n");
    for (int i = 0; i < topology->num_links; i++) {
        printf("    %s: %s -> %s (weight: %d)\n", topology->links[i]->name, topology->links[i]->node1->name, topology->links[i]->node2->name, topology->links[i]->weight);
    }

    return 0;
}

int free_topology(topology_t *topology) {
    // Free nodes
    for (int i = 0; i < topology->num_nodes; i++) {
        free(topology->nodes[i]);
    }

    // Free links
    for (int i = 0; i < topology->num_links; i++) {
        free(topology->links[i]);
    }

    return 0;
}