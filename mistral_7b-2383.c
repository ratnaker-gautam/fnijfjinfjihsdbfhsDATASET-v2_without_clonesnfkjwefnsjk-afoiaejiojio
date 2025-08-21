//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

typedef struct {
    int vertex;
    struct edge* next;
} adjacency_list;

typedef struct {
    int data;
    int visited;
} vertex;

typedef struct {
    int source;
    int destination;
    int weight;
} edge;

vertex graph[MAX_VERTICES];
adjacency_list* adj_list[MAX_VERTICES];
int num_vertices, num_edges;

void add_edge(int source, int destination, int weight) {
    edge new_edge = {.source = source, .destination = destination, .weight = weight};

    adjacency_list* new_adj_list = (adjacency_list*) malloc(sizeof(adjacency_list));
    new_adj_list->vertex = destination;
    new_adj_list->next = adj_list[source];
    adj_list[source] = new_adj_list;

    adjacency_list* new_adj_list_reverse = (adjacency_list*) malloc(sizeof(adjacency_list));
    new_adj_list_reverse->vertex = source;
    new_adj_list_reverse->next = adj_list[destination];
    adj_list[destination] = new_adj_list_reverse;
}

void bfs(int source) {
    vertex queue[MAX_VERTICES];
    int front = -1, rear = -1;
    graph[source].visited = 1;

    queue[++rear] = (vertex) {.data = source, .visited = 1};

    while (front < rear) {
        int current = queue[front++].data;

        printf("Visited vertex %d\n", current);

        for (adjacency_list* current_adj = adj_list[current]; current_adj != NULL; current_adj = current_adj->next) {
            int neighbor = current_adj->vertex;

            if (graph[neighbor].visited == 0) {
                graph[neighbor].visited = 1;
                queue[++rear] = (vertex) {.data = neighbor, .visited = 1};
            }
        }
    }
}

int main() {
    num_vertices = 5;
    num_edges = 6;

    for (int i = 0; i < num_vertices; i++) {
        graph[i].data = i;
        adj_list[i] = NULL;
        graph[i].visited = 0;
    }

    add_edge(0, 1, 4);
    add_edge(0, 2, 2);
    add_edge(1, 2, 5);
    add_edge(1, 3, 3);
    add_edge(2, 3, 1);
    add_edge(2, 4, 6);

    bfs(0);

    return 0;
}