//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[20];
} Vertex;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

typedef struct Graph {
    Vertex vertices[MAX_VERTICES];
    int num_vertices;
    int num_edges;
    Edge edges[MAX_EDGES];
} Graph;

void add_vertex(Graph *graph, int id, char *name) {
    strcpy(graph->vertices[graph->num_vertices].name, name);
    graph->vertices[graph->num_vertices].id = id;
    graph->num_vertices++;
}

void add_edge(Graph *graph, int source, int destination, int weight) {
    graph->edges[graph->num_edges].source = source;
    graph->edges[graph->num_edges].destination = destination;
    graph->edges[graph->num_edges].weight = weight;
    graph->num_edges++;
}

bool has_edge(Graph *graph, int source, int destination) {
    for (int i = 0; i < graph->num_edges; i++) {
        if (graph->edges[i].source == source && graph->edges[i].destination == destination) {
            return true;
        }
        if (graph->edges[i].source == destination && graph->edges[i].destination == source) {
            return true;
        }
    }
    return false;
}

bool bfs(Graph *graph, int source) {
    bool visited[MAX_VERTICES] = {false};
    int queue[MAX_VERTICES] = {-1};
    int front = -1, rear = -1;

    visited[source] = true;
    queue[++rear] = source;

    while (front < rear) {
        int current = queue[front++];

        for (int i = 0; i < graph->num_vertices; i++) {
            if (!visited[i] && has_edge(graph, current, i)) {
                visited[i] = true;
                queue[++rear] = i;
            }
        }
    }

    return true;
}

int main() {
    Graph graph;
    graph.num_vertices = 0;
    graph.num_edges = 0;

    add_vertex(&graph, 1, "A");
    add_vertex(&graph, 2, "B");
    add_vertex(&graph, 3, "C");
    add_vertex(&graph, 4, "D");

    add_edge(&graph, 1, 2, 5);
    add_edge(&graph, 1, 3, 3);
    add_edge(&graph, 2, 3, 1);
    add_edge(&graph, 2, 4, 2);
    add_edge(&graph, 3, 4, 6);

    printf("Graph representation:\n");
    for (int i = 0; i < graph.num_vertices; i++) {
        printf("Vertex %d: %s\n", graph.vertices[i].id, graph.vertices[i].name);
        for (int j = 0; j < graph.num_vertices; j++) {
            if (has_edge(&graph, i, j)) {
                printf("\tEdge to Vertex %d with weight %d\n", j, graph.edges[i * graph.num_vertices + j].weight);
            }
        }
    }

    printf("\nBreadth First Search from Vertex 1:\n");
    bfs(&graph, 1);

    return 0;
}