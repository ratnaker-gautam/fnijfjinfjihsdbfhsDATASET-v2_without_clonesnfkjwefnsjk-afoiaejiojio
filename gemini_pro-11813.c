//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VERTICES 1000

typedef struct {
    int vertices_count;
    int edges_count;
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
} graph_t;

typedef struct {
    int vertex_a;
    int vertex_b;
} edge_t;

graph_t *
graph_create(int vertices_count)
{
    graph_t *graph = calloc(1, sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }

    graph->vertices_count = vertices_count;
    graph->edges_count = 0;
    memset(graph->adj_matrix, 0, sizeof(graph->adj_matrix));

    return graph;
}

void
graph_destroy(graph_t *graph)
{
    if (graph != NULL) {
        free(graph);
    }
}

bool
graph_is_valid(graph_t *graph)
{
    if (graph == NULL) {
        return false;
    }

    if (graph->vertices_count <= 0 || graph->vertices_count > MAX_VERTICES) {
        return false;
    }

    if (graph->edges_count < 0 || graph->edges_count > graph->vertices_count * (graph->vertices_count - 1) / 2) {
        return false;
    }

    for (int i = 0; i < graph->vertices_count; i++) {
        for (int j = 0; j < graph->vertices_count; j++) {
            if (graph->adj_matrix[i][j] < 0 || graph->adj_matrix[i][j] > 1) {
                return false;
            }
        }
    }

    return true;
}

bool
graph_add_edge(graph_t *graph, edge_t *edge)
{
    if (graph == NULL || edge == NULL) {
        return false;
    }

    if (edge->vertex_a < 0 || edge->vertex_a >= graph->vertices_count) {
        return false;
    }

    if (edge->vertex_b < 0 || edge->vertex_b >= graph->vertices_count) {
        return false;
    }

    if (graph->adj_matrix[edge->vertex_a][edge->vertex_b] == 1) {
        return false;
    }

    graph->adj_matrix[edge->vertex_a][edge->vertex_b] = 1;
    graph->edges_count++;

    return true;
}

bool
graph_remove_edge(graph_t *graph, edge_t *edge)
{
    if (graph == NULL || edge == NULL) {
        return false;
    }

    if (edge->vertex_a < 0 || edge->vertex_a >= graph->vertices_count) {
        return false;
    }

    if (edge->vertex_b < 0 || edge->vertex_b >= graph->vertices_count) {
        return false;
    }

    if (graph->adj_matrix[edge->vertex_a][edge->vertex_b] == 0) {
        return false;
    }

    graph->adj_matrix[edge->vertex_a][edge->vertex_b] = 0;
    graph->edges_count--;

    return true;
}

bool
graph_has_edge(graph_t *graph, edge_t *edge)
{
    if (graph == NULL || edge == NULL) {
        return false;
    }

    if (edge->vertex_a < 0 || edge->vertex_a >= graph->vertices_count) {
        return false;
    }

    if (edge->vertex_b < 0 || edge->vertex_b >= graph->vertices_count) {
        return false;
    }

    return graph->adj_matrix[edge->vertex_a][edge->vertex_b] == 1;
}

bool
graph_is_connected(graph_t *graph)
{
    if (graph == NULL) {
        return false;
    }

    for (int i = 0; i < graph->vertices_count; i++) {
        for (int j = 0; j < graph->vertices_count; j++) {
            if (graph->adj_matrix[i][j] == 0 && i != j) {
                return false;
            }
        }
    }

    return true;
}

bool
graph_is_tree(graph_t *graph)
{
    if (graph == NULL) {
        return false;
    }

    if (!graph_is_connected(graph)) {
        return false;
    }

    int edges_count = 0;
    for (int i = 0; i < graph->vertices_count; i++) {
        for (int j = 0; j < graph->vertices_count; j++) {
            edges_count += graph->adj_matrix[i][j];
        }
    }

    if (edges_count != graph->vertices_count - 1) {
        return false;
    }

    return true;
}

void
graph_print(graph_t *graph)
{
    if (graph == NULL) {
        return;
    }

    for (int i = 0; i < graph->vertices_count; i++) {
        for (int j = 0; j < graph->vertices_count; j++) {
            printf("%d ", graph->adj_matrix[i][j]);
        }
        printf("\n");
    }
}

int
main(void)
{
    graph_t *graph = graph_create(5);
    if (graph == NULL) {
        return EXIT_FAILURE;
    }

    edge_t edges[] = {
        {0, 1},
        {1, 2},
        {2, 3},
        {3, 4},
        {4, 0},
    };

    for (int i = 0; i < sizeof(edges) / sizeof(edges[0]); i++) {
        if (!graph_add_edge(graph, &edges[i])) {
            return EXIT_FAILURE;
        }
    }

    graph_print(graph);

    if (!graph_is_valid(graph)) {
        return EXIT_FAILURE;
    }

    if (!graph_is_connected(graph)) {
        return EXIT_FAILURE;
    }

    if (!graph_is_tree(graph)) {
        return EXIT_FAILURE;
    }

    edge_t edge = {0, 2};
    if (!graph_remove_edge(graph, &edge)) {
        return EXIT_FAILURE;
    }

    graph_print(graph);

    if (!graph_is_valid(graph)) {
        return EXIT_FAILURE;
    }

    if (!graph_is_connected(graph)) {
        return EXIT_FAILURE;
    }

    if (graph_is_tree(graph)) {
        return EXIT_FAILURE;
    }

    graph_destroy(graph);

    return EXIT_SUCCESS;
}