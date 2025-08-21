//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int value;
    struct Node *next;
} Node;

// Graph structure
typedef struct Graph {
    int num_vertices;
    Node **adj_list; // Array of pointers to adjacency lists
} Graph;

// Create a new graph with 'num_vertices' vertices
Graph *create_graph(int num_vertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->adj_list = (Node **)malloc(num_vertices * sizeof(Node *));
    for (int i = 0; i < num_vertices; i++) {
        graph->adj_list[i] = NULL;
    }
    return graph;
}

// Add an edge between 'src' and 'dest' vertices
void add_edge(Graph *graph, int src, int dest) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->value = dest;
    new_node->next = graph->adj_list[src];
    graph->adj_list[src] = new_node;
}

// Print the adjacency list representation of the graph
void print_graph(Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: ", i);
        Node *curr = graph->adj_list[i];
        while (curr != NULL) {
            printf("%d -> ", curr->value);
            curr = curr->next;
        }
        printf("NULL\n");
    }
}

// Depth-First Search (DFS) traversal of the graph
void dfs(Graph *graph, int start) {
    int visited[graph->num_vertices];
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = 0;
    }

    dfs_visit(graph, start, visited);
}

// Recursive DFS visit function
void dfs_visit(Graph *graph, int vertex, int *visited) {
    visited[vertex] = 1;
    printf("Visiting vertex %d\n", vertex);

    Node *curr = graph->adj_list[vertex];
    while (curr != NULL) {
        if (!visited[curr->value]) {
            dfs_visit(graph, curr->value, visited);
        }
        curr = curr->next;
    }
}

int main() {
    // Create a graph with 5 vertices
    Graph *graph = create_graph(5);

    // Add edges to the graph
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 4);

    // Print the adjacency list representation of the graph
    print_graph(graph);

    // Perform Depth-First Search (DFS) traversal
    dfs(graph, 0);

    return 0;
}