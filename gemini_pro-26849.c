//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: secure
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Graph {
    int num_vertices;
    int num_edges;
    Node **adj_list;
} Graph;

Graph *create_graph(int num_vertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->num_edges = 0;
    graph->adj_list = (Node **)malloc(num_vertices * sizeof(Node *));
    for (int i = 0; i < num_vertices; i++) {
        graph->adj_list[i] = NULL;
    }
    return graph;
}

void add_edge(Graph *graph, int src, int dest) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = dest;
    new_node->next = graph->adj_list[src];
    graph->adj_list[src] = new_node;
    graph->num_edges++;
}

void print_graph(Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        Node *curr = graph->adj_list[i];
        printf("%d: ", i);
        while (curr != NULL) {
            printf("%d -> ", curr->data);
            curr = curr->next;
        }
        printf("\n");
    }
}

void dfs(Graph *graph, int start) {
    int *visited = (int *)calloc(graph->num_vertices, sizeof(int));
    dfs_helper(graph, start, visited);
    free(visited);
}

void dfs_helper(Graph *graph, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);
    Node *curr = graph->adj_list[start];
    while (curr != NULL) {
        if (!visited[curr->data]) {
            dfs_helper(graph, curr->data, visited);
        }
        curr = curr->next;
    }
}

void bfs(Graph *graph, int start) {
    int *visited = (int *)calloc(graph->num_vertices, sizeof(int));
    int *queue = (int *)malloc(graph->num_vertices * sizeof(int));
    int front = 0;
    int rear = 0;
    queue[rear++] = start;
    visited[start] = 1;
    while (front != rear) {
        int curr = queue[front++];
        printf("%d ", curr);
        Node *neighbor = graph->adj_list[curr];
        while (neighbor != NULL) {
            if (!visited[neighbor->data]) {
                queue[rear++] = neighbor->data;
                visited[neighbor->data] = 1;
            }
            neighbor = neighbor->next;
        }
    }
    free(visited);
    free(queue);
}

int main() {
    Graph *graph = create_graph(5);
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 4);

    printf("Graph:\n");
    print_graph(graph);

    printf("\nDFS:\n");
    dfs(graph, 0);

    printf("\n\nBFS:\n");
    bfs(graph, 0);

    return 0;
}