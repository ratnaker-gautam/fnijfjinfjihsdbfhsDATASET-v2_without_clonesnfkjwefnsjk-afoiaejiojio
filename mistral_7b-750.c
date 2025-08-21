//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_VERTICES 100

typedef struct {
    int adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

void print_graph(Graph* graph) {
    printf("Adjacency Matrix Representation of the Graph:\n");
    for (int i = 0; i < graph->num_vertices; ++i) {
        printf("\nVertex %d: ", i);
        for (int j = 0; j < graph->num_vertices; ++j)
            printf(" %d", graph->adj_matrix[i][j]);
    }
}

bool add_edge(Graph* graph, int src, int dest) {
    if (src >= graph->num_vertices || dest >= graph->num_vertices) {
        fprintf(stderr, "Invalid vertices.\n");
        return false;
    }

    graph->adj_matrix[src][dest] = 1;
    graph->adj_matrix[dest][src] = 1;

    graph->num_vertices++;
    return true;
}

void depth_first_search(Graph* graph, int src, bool* visited) {
    visited[src] = true;
    printf("Visited vertex %d.\n", src);

    for (int i = 0; i < graph->num_vertices; ++i) {
        if (graph->adj_matrix[src][i] && !visited[i]) {
            visited[i] = true;
            depth_first_search(graph, i, visited);
        }
    }
}

bool has_cycle(Graph* graph) {
    bool* visited = calloc(graph->num_vertices, sizeof(bool));

    for (int i = 0; i < graph->num_vertices; ++i) {
        if (!visited[i]) {
            depth_first_search(graph, i, visited);
            if (feof(stdin)) { // User interrupt
                free(visited);
                return false;
            }
        }
    }

    free(visited);

    // Check for self-loops
    for (int i = 0; i < graph->num_vertices; ++i) {
        if (graph->adj_matrix[i][i])
            return true;
    }

    return false;
}

int main() {
    srand(time(NULL));

    Graph graph = {0};

    // Generate random graph
    for (int i = 0; i < 10; ++i) {
        int src = rand() % MAX_VERTICES;
        int dest = rand() % MAX_VERTICES;
        add_edge(&graph, src, dest);
        usleep(10000); // Add delay for better visualization
    }

    print_graph(&graph);

    if (has_cycle(&graph))
        printf("\nGraph has a cycle.\n");
    else
        printf("\nGraph is acyclic.\n");

    return 0;
}