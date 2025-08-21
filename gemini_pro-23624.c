//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct node {
    int id;
    char *name;
    int num_edges;
    int *edges;
} node_t;

typedef struct graph {
    int num_nodes;
    int num_edges;
    node_t *nodes;
} graph_t;

graph_t *create_graph() {
    graph_t *graph = malloc(sizeof(graph_t));
    if (graph == NULL) {
        return NULL;
    }

    graph->num_nodes = 0;
    graph->num_edges = 0;
    graph->nodes = NULL;

    return graph;
}

void destroy_graph(graph_t *graph) {
    if (graph == NULL) {
        return;
    }

    for (int i = 0; i < graph->num_nodes; i++) {
        free(graph->nodes[i].name);
        free(graph->nodes[i].edges);
    }

    free(graph->nodes);
    free(graph);
}

node_t *create_node(int id, char *name) {
    node_t *node = malloc(sizeof(node_t));
    if (node == NULL) {
        return NULL;
    }

    node->id = id;
    node->name = strdup(name);
    node->num_edges = 0;
    node->edges = NULL;

    return node;
}

void destroy_node(node_t *node) {
    if (node == NULL) {
        return;
    }

    free(node->name);
    free(node->edges);
    free(node);
}

bool add_node_to_graph(graph_t *graph, node_t *node) {
    if (graph == NULL || node == NULL) {
        return false;
    }

    graph->nodes = realloc(graph->nodes, (graph->num_nodes + 1) * sizeof(node_t));
    if (graph->nodes == NULL) {
        return false;
    }

    graph->nodes[graph->num_nodes] = *node;
    graph->num_nodes++;

    return true;
}

bool add_edge_to_graph(graph_t *graph, int node1_id, int node2_id) {
    if (graph == NULL || node1_id < 0 || node1_id >= graph->num_nodes || node2_id < 0 || node2_id >= graph->num_nodes) {
        return false;
    }

    node_t *node1 = &graph->nodes[node1_id];
    node_t *node2 = &graph->nodes[node2_id];

    node1->edges = realloc(node1->edges, (node1->num_edges + 1) * sizeof(int));
    if (node1->edges == NULL) {
        return false;
    }

    node1->edges[node1->num_edges] = node2_id;
    node1->num_edges++;

    node2->edges = realloc(node2->edges, (node2->num_edges + 1) * sizeof(int));
    if (node2->edges == NULL) {
        return false;
    }

    node2->edges[node2->num_edges] = node1_id;
    node2->num_edges++;

    graph->num_edges++;

    return true;
}

void print_graph(graph_t *graph) {
    if (graph == NULL) {
        return;
    }

    for (int i = 0; i < graph->num_nodes; i++) {
        printf("Node %d: %s\n", graph->nodes[i].id, graph->nodes[i].name);
        for (int j = 0; j < graph->nodes[i].num_edges; j++) {
            printf("  Edge to node %d\n", graph->nodes[i].edges[j]);
        }
    }
}

int main() {
    graph_t *graph = create_graph();

    node_t *node1 = create_node(1, "Node 1");
    node_t *node2 = create_node(2, "Node 2");
    node_t *node3 = create_node(3, "Node 3");

    add_node_to_graph(graph, node1);
    add_node_to_graph(graph, node2);
    add_node_to_graph(graph, node3);

    add_edge_to_graph(graph, 1, 2);
    add_edge_to_graph(graph, 1, 3);
    add_edge_to_graph(graph, 2, 3);

    print_graph(graph);

    destroy_node(node1);
    destroy_node(node2);
    destroy_node(node3);

    destroy_graph(graph);

    return 0;
}