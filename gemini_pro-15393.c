//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Graph node
struct Node {
    int value;
    struct Node *next;
};

// Graph
struct Graph {
    int num_vertices;
    struct Node **nodes;
};

// Create a new graph
struct Graph *create_graph(int num_vertices) {
    struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
    graph->num_vertices = num_vertices;
    graph->nodes = (struct Node **)malloc(sizeof(struct Node *) * num_vertices);
    for (int i = 0; i < num_vertices; i++) {
        graph->nodes[i] = NULL;
    }
    return graph;
}

// Add an edge to the graph
void add_edge(struct Graph *graph, int source, int destination) {
    if (source < 0 || source >= graph->num_vertices || destination < 0 || destination >= graph->num_vertices) {
        printf("Invalid vertex\n");
        return;
    }

    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    new_node->value = destination;
    new_node->next = graph->nodes[source];
    graph->nodes[source] = new_node;
}

// Print the graph
void print_graph(struct Graph *graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        struct Node *node = graph->nodes[i];
        printf("Vertex %d: ", i);
        while (node != NULL) {
            printf("%d ", node->value);
            node = node->next;
        }
        printf("\n");
    }
}

// Depth-first search
void dfs(struct Graph *graph, int starting_vertex) {
    int *visited = (int *)malloc(sizeof(int) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = 0;
    }

    dfs_recursive(graph, starting_vertex, visited);

    free(visited);
}

// Recursive DFS helper function
void dfs_recursive(struct Graph *graph, int vertex, int *visited) {
    if (visited[vertex]) {
        return;
    }

    visited[vertex] = 1;
    printf("Visiting vertex %d\n", vertex);

    struct Node *node = graph->nodes[vertex];
    while (node != NULL) {
        dfs_recursive(graph, node->value, visited);
        node = node->next;
    }
}

// Breadth-first search
void bfs(struct Graph *graph, int starting_vertex) {
    int *visited = (int *)malloc(sizeof(int) * graph->num_vertices);
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = 0;
    }

    int *queue = (int *)malloc(sizeof(int) * graph->num_vertices);
    int front = 0;
    int rear = 0;

    queue[rear++] = starting_vertex;
    visited[starting_vertex] = 1;

    while (front != rear) {
        int vertex = queue[front++];

        printf("Visiting vertex %d\n", vertex);

        struct Node *node = graph->nodes[vertex];
        while (node != NULL) {
            if (!visited[node->value]) {
                queue[rear++] = node->value;
                visited[node->value] = 1;
            }
            node = node->next;
        }
    }

    free(visited);
    free(queue);
}

int main() {
    // Create a graph
    struct Graph *graph = create_graph(5);

    // Add edges to the graph
    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 4);
    add_edge(graph, 3, 4);

    // Print the graph
    print_graph(graph);

    // Depth-first search
    printf("Depth-first search:\n");
    dfs(graph, 0);

    // Breadth-first search
    printf("Breadth-first search:\n");
    bfs(graph, 0);

    return 0;
}