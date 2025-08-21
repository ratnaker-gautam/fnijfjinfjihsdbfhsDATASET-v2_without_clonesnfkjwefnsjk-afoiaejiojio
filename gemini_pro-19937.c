//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: ultraprecise
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct graph_node {
    int value;
    size_t weight;
    size_t count;
    struct graph_node *next;
} graph_node_t;

typedef struct graph {
    graph_node_t **nodes;
    size_t count;
} graph_t;

graph_t *graph_create(size_t count) {
    graph_t *graph = malloc(sizeof(graph_t));
    if (graph == NULL) {
        return NULL;
    }

    graph->nodes = malloc(sizeof(graph_node_t *) * count);
    if (graph->nodes == NULL) {
        free(graph);
        return NULL;
    }

    for (size_t i = 0; i < count; i++) {
        graph->nodes[i] = NULL;
    }

    graph->count = count;

    return graph;
}

void graph_destroy(graph_t *graph) {
    if (graph == NULL) {
        return;
    }

    for (size_t i = 0; i < graph->count; i++) {
        graph_node_t *node = graph->nodes[i];
        while (node != NULL) {
            graph_node_t *next = node->next;
            free(node);
            node = next;
        }
    }

    free(graph->nodes);
    free(graph);
}

int graph_add_edge(graph_t *graph, size_t from, size_t to, size_t weight) {
    if (graph == NULL || from >= graph->count || to >= graph->count) {
        return -1;
    }

    graph_node_t *node = graph->nodes[from];
    while (node != NULL) {
        if (node->value == to) {
            node->weight = weight;
            return 0;
        }

        node = node->next;
    }

    node = malloc(sizeof(graph_node_t));
    if (node == NULL) {
        return -1;
    }

    node->value = to;
    node->weight = weight;
    node->count = 1;
    node->next = graph->nodes[from];

    graph->nodes[from] = node;

    return 0;
}

int graph_remove_edge(graph_t *graph, size_t from, size_t to) {
    if (graph == NULL || from >= graph->count || to >= graph->count) {
        return -1;
    }

    graph_node_t *node = graph->nodes[from];
    graph_node_t *prev = NULL;
    while (node != NULL) {
        if (node->value == to) {
            if (prev != NULL) {
                prev->next = node->next;
            } else {
                graph->nodes[from] = node->next;
            }

            free(node);
            return 0;
        }

        prev = node;
        node = node->next;
    }

    return -1;
}

int graph_get_weight(graph_t *graph, size_t from, size_t to) {
    if (graph == NULL || from >= graph->count || to >= graph->count) {
        return -1;
    }

    graph_node_t *node = graph->nodes[from];
    while (node != NULL) {
        if (node->value == to) {
            return node->weight;
        }

        node = node->next;
    }

    return -1;
}

int graph_get_count(graph_t *graph, size_t from, size_t to) {
    if (graph == NULL || from >= graph->count || to >= graph->count) {
        return -1;
    }

    graph_node_t *node = graph->nodes[from];
    while (node != NULL) {
        if (node->value == to) {
            return node->count;
        }

        node = node->next;
    }

    return -1;
}

int graph_print(graph_t *graph) {
    if (graph == NULL) {
        return -1;
    }

    for (size_t i = 0; i < graph->count; i++) {
        graph_node_t *node = graph->nodes[i];
        printf("%zu: ", i);
        while (node != NULL) {
            printf("%zu (%zu) ", node->value, node->weight);
            node = node->next;
        }
        printf("\n");
    }

    return 0;
}

int main() {
    graph_t *graph = graph_create(5);
    if (graph == NULL) {
        return -1;
    }

    graph_add_edge(graph, 0, 1, 1);
    graph_add_edge(graph, 0, 2, 2);
    graph_add_edge(graph, 1, 2, 3);
    graph_add_edge(graph, 1, 3, 4);
    graph_add_edge(graph, 2, 3, 5);
    graph_add_edge(graph, 3, 4, 6);

    graph_print(graph);

    graph_remove_edge(graph, 1, 2);

    graph_print(graph);

    graph_destroy(graph);

    return 0;
}