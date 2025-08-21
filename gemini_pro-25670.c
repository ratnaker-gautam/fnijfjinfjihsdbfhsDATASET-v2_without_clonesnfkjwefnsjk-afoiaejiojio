//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct node {
    char name[100];
    char ip_address[100];
    int num_links;
    struct link *links;
} node_t;

typedef struct link {
    char name[100];
    node_t *node1;
    node_t *node2;
    int weight;
} link_t;

typedef struct graph {
    node_t nodes[MAX_NODES];
    link_t links[MAX_LINKS];
    int num_nodes;
    int num_links;
} graph_t;

void print_graph(graph_t *graph) {
    int i, j;

    for (i = 0; i < graph->num_nodes; i++) {
        printf("Node: %s\n", graph->nodes[i].name);
        printf("IP Address: %s\n", graph->nodes[i].ip_address);
        printf("Number of Links: %d\n", graph->nodes[i].num_links);
        for (j = 0; j < graph->nodes[i].num_links; j++) {
            printf("  Link: %s\n", graph->nodes[i].links[j].name);
            printf("    Node 1: %s\n", graph->nodes[i].links[j].node1->name);
            printf("    Node 2: %s\n", graph->nodes[i].links[j].node2->name);
            printf("    Weight: %d\n", graph->nodes[i].links[j].weight);
        }
    }
}

int main() {
    graph_t graph;

    // Initialize the graph
    graph.num_nodes = 0;
    graph.num_links = 0;

    // Add nodes to the graph
    node_t node1;
    strcpy(node1.name, "Node 1");
    strcpy(node1.ip_address, "192.168.1.1");
    node1.num_links = 0;
    node1.links = NULL;
    graph.nodes[graph.num_nodes++] = node1;

    node_t node2;
    strcpy(node2.name, "Node 2");
    strcpy(node2.ip_address, "192.168.1.2");
    node2.num_links = 0;
    node2.links = NULL;
    graph.nodes[graph.num_nodes++] = node2;

    node_t node3;
    strcpy(node3.name, "Node 3");
    strcpy(node3.ip_address, "192.168.1.3");
    node3.num_links = 0;
    node3.links = NULL;
    graph.nodes[graph.num_nodes++] = node3;

    // Add links to the graph
    link_t link1;
    strcpy(link1.name, "Link 1");
    link1.node1 = &graph.nodes[0];
    link1.node2 = &graph.nodes[1];
    link1.weight = 10;
    graph.links[graph.num_links++] = link1;

    link_t link2;
    strcpy(link2.name, "Link 2");
    link2.node1 = &graph.nodes[1];
    link2.node2 = &graph.nodes[2];
    link2.weight = 20;
    graph.links[graph.num_links++] = link2;

    link_t link3;
    strcpy(link3.name, "Link 3");
    link3.node1 = &graph.nodes[0];
    link3.node2 = &graph.nodes[2];
    link3.weight = 30;
    graph.links[graph.num_links++] = link3;

    // Print the graph
    print_graph(&graph);

    return 0;
}