//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct node {
    int id;
    int num_edges;
    struct edge *edges;
} node_t;

typedef struct edge {
    int id;
    int weight;
    struct node *source;
    struct node *destination;
} edge_t;

typedef struct graph {
    int num_nodes;
    int num_edges;
    struct node *nodes;
    struct edge *edges;
} graph_t;

graph_t *create_graph(int num_nodes, int num_edges) {
    graph_t *graph = malloc(sizeof(graph_t));
    if (graph == NULL) {
        return NULL;
    }

    graph->num_nodes = num_nodes;
    graph->num_edges = num_edges;

    graph->nodes = malloc(sizeof(node_t) * num_nodes);
    if (graph->nodes == NULL) {
        free(graph);
        return NULL;
    }

    graph->edges = malloc(sizeof(edge_t) * num_edges);
    if (graph->edges == NULL) {
        free(graph->nodes);
        free(graph);
        return NULL;
    }

    for (int i = 0; i < num_nodes; i++) {
        graph->nodes[i].id = i;
        graph->nodes[i].num_edges = 0;
        graph->nodes[i].edges = NULL;
    }

    for (int i = 0; i < num_edges; i++) {
        graph->edges[i].id = i;
        graph->edges[i].weight = 0;
        graph->edges[i].source = NULL;
        graph->edges[i].destination = NULL;
    }

    return graph;
}

void destroy_graph(graph_t *graph) {
    if (graph == NULL) {
        return;
    }

    for (int i = 0; i < graph->num_nodes; i++) {
        free(graph->nodes[i].edges);
    }

    free(graph->nodes);
    free(graph->edges);
    free(graph);
}

int add_edge(graph_t *graph, int source_id, int destination_id, int weight) {
    if (graph == NULL) {
        return -1;
    }

    if (source_id < 0 || source_id >= graph->num_nodes) {
        return -1;
    }

    if (destination_id < 0 || destination_id >= graph->num_nodes) {
        return -1;
    }

    if (weight < 0) {
        return -1;
    }

    edge_t *edge = malloc(sizeof(edge_t));
    if (edge == NULL) {
        return -1;
    }

    edge->id = graph->num_edges;
    edge->weight = weight;
    edge->source = &graph->nodes[source_id];
    edge->destination = &graph->nodes[destination_id];

    graph->edges[graph->num_edges] = *edge;
    graph->num_edges++;

    graph->nodes[source_id].num_edges++;
    graph->nodes[source_id].edges = realloc(graph->nodes[source_id].edges, sizeof(edge_t) * graph->nodes[source_id].num_edges);
    graph->nodes[source_id].edges[graph->nodes[source_id].num_edges - 1] = *edge;

    graph->nodes[destination_id].num_edges++;
    graph->nodes[destination_id].edges = realloc(graph->nodes[destination_id].edges, sizeof(edge_t) * graph->nodes[destination_id].num_edges);
    graph->nodes[destination_id].edges[graph->nodes[destination_id].num_edges - 1] = *edge;

    return 0;
}

int remove_edge(graph_t *graph, int edge_id) {
    if (graph == NULL) {
        return -1;
    }

    if (edge_id < 0 || edge_id >= graph->num_edges) {
        return -1;
    }

    edge_t *edge = &graph->edges[edge_id];

    for (int i = 0; i < edge->source->num_edges; i++) {
        if (edge->source->edges[i].id == edge_id) {
            edge->source->edges[i] = edge->source->edges[edge->source->num_edges - 1];
            edge->source->num_edges--;
            break;
        }
    }

    for (int i = 0; i < edge->destination->num_edges; i++) {
        if (edge->destination->edges[i].id == edge_id) {
            edge->destination->edges[i] = edge->destination->edges[edge->destination->num_edges - 1];
            edge->destination->num_edges--;
            break;
        }
    }

    graph->num_edges--;
    graph->edges[edge_id] = graph->edges[graph->num_edges];

    free(edge);

    return 0;
}

int get_edge_weight(graph_t *graph, int edge_id) {
    if (graph == NULL) {
        return -1;
    }

    if (edge_id < 0 || edge_id >= graph->num_edges) {
        return -1;
    }

    return graph->edges[edge_id].weight;
}

int set_edge_weight(graph_t *graph, int edge_id, int weight) {
    if (graph == NULL) {
        return -1;
    }

    if (edge_id < 0 || edge_id >= graph->num_edges) {
        return -1;
    }

    if (weight < 0) {
        return -1;
    }

    graph->edges[edge_id].weight = weight;

    return 0;
}

int main() {
    graph_t *graph = create_graph(5, 6);
    if (graph == NULL) {
        return 1;
    }

    add_edge(graph, 0, 1, 1);
    add_edge(graph, 0, 2, 2);
    add_edge(graph, 1, 2, 3);
    add_edge(graph, 2, 3, 4);
    add_edge(graph, 2, 4, 5);
    add_edge(graph, 3, 4, 6);

    printf("The graph has %d nodes and %d edges.\n", graph->num_nodes, graph->num_edges);

    for (int i = 0; i < graph->num_edges; i++) {
        printf("Edge %d: %d -> %d (weight %d)\n", graph->edges[i].id, graph->edges[i].source->id, graph->edges[i].destination->id, graph->edges[i].weight);
    }

    destroy_graph(graph);

    return 0;
}