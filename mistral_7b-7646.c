//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTICES 100
#define MAX_EDGES 500

typedef struct {
    int data;
    int visited;
} Vertex;

typedef struct {
    int source;
    int destination;
    int weight;
} Edge;

Vertex graph[MAX_VERTICES];
int num_vertices = 0, num_edges = 0;
Edge edge_list[MAX_EDGES];

void add_edge(int source, int destination, int weight) {
    edge_list[num_edges].source = source;
    edge_list[num_edges].destination = destination;
    edge_list[num_edges].weight = weight;
    num_edges++;
}

void depth_first_search(int source) {
    int i;
    graph[source].visited = 1;
    printf("%d ", source);

    for (i = 0; i < num_vertices; i++) {
        if (graph[i].visited == 0 && graph[source].data == edge_list[i].source) {
            depth_first_search(i);
        }
    }
}

void create_graph() {
    int i, j;

    graph[0].data = 0;
    add_edge(0, 1, 5);
    add_edge(0, 2, 3);

    graph[1].data = 1;
    add_edge(1, 0, 5);
    add_edge(1, 2, 2);
    add_edge(1, 3, 8);

    graph[2].data = 2;
    add_edge(2, 0, 3);
    add_edge(2, 1, 2);
    add_edge(2, 3, 4);
    add_edge(2, 4, 2);

    graph[3].data = 3;
    add_edge(3, 1, 8);
    add_edge(3, 2, 4);
    add_edge(3, 4, 9);

    graph[4].data = 4;
    add_edge(4, 2, 2);
    add_edge(4, 3, 9);

    num_vertices = 5;
}

int main() {
    create_graph();
    depth_first_search(0);
    printf("\n");

    return 0;
}