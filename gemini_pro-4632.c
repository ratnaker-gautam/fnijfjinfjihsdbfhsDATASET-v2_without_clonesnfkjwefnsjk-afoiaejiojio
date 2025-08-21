//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Graph representation using adjacency list
typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Graph {
    int num_vertices;
    Node** adj_list;
} Graph;

// Function to create a new graph
Graph* create_graph(int num_vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->adj_list = (Node**)malloc(num_vertices * sizeof(Node*));

    for (int i = 0; i < num_vertices; i++) {
        graph->adj_list[i] = NULL;
    }

    return graph;
}

// Function to add an edge to the graph
void add_edge(Graph* graph, int src, int dest) {
    // Create a new node
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = dest;
    new_node->next = NULL;

    // Add the new node to the adjacency list of the source vertex
    new_node->next = graph->adj_list[src];
    graph->adj_list[src] = new_node;
}

// Function to print the graph
void print_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("%d: ", i);
        Node* temp = graph->adj_list[i];
        while (temp) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Function to perform topological sorting on the graph
void topological_sort(Graph* graph) {
    // Initialize stack for topological ordering
    Node* stack = NULL;

    // Initialize visited flag for vertices
    bool* visited = (bool*)malloc(graph->num_vertices * sizeof(bool));
    for (int i = 0; i < graph->num_vertices; i++) {
        visited[i] = false;
    }

    // Iterate over each vertex in the graph
    for (int i = 0; i < graph->num_vertices; i++) {
        if (!visited[i]) {
            topological_sort_helper(graph, i, &stack, visited);
        }
    }

    // Print the topological order
    printf("Topological order: ");
    while (stack) {
        printf("%d -> ", stack->data);
        stack = stack->next;
    }
    printf("\n");
}

// Helper function for topological sorting
void topological_sort_helper(Graph* graph, int vertex, Node** stack, bool* visited) {
    // Mark the vertex as visited
    visited[vertex] = true;

    // Recursively visit all adjacent vertices
    Node* temp = graph->adj_list[vertex];
    while (temp) {
        if (!visited[temp->data]) {
            topological_sort_helper(graph, temp->data, stack, visited);
        }
        temp = temp->next;
    }

    // Push the vertex onto the stack
    temp = (Node*)malloc(sizeof(Node));
    temp->data = vertex;
    temp->next = *stack;
    *stack = temp;
}

int main() {
    // Create a Cyber City graph with 12 nodes representing districts
    Graph* cyber_city = create_graph(12);

    // Add edges representing connections between districts
    add_edge(cyber_city, 0, 1);
    add_edge(cyber_city, 1, 2);
    add_edge(cyber_city, 2, 3);
    add_edge(cyber_city, 3, 4);
    add_edge(cyber_city, 4, 5);
    add_edge(cyber_city, 5, 6);
    add_edge(cyber_city, 6, 7);
    add_edge(cyber_city, 7, 8);
    add_edge(cyber_city, 8, 9);
    add_edge(cyber_city, 9, 10);
    add_edge(cyber_city, 10, 11);
    add_edge(cyber_city, 11, 0);

    // Print the graph
    printf("Cyber City Graph:\n");
    print_graph(cyber_city);

    // Perform topological sorting on the graph
    printf("\nTopological Sort:\n");
    topological_sort(cyber_city);

    return 0;
}