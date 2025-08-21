//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define VERTEX_COUNT 512
#define GRAPH_CAPACITY 1024

typedef struct {
    int vertex_count;
    bool adjacency_matrix[VERTEX_COUNT][VERTEX_COUNT];
} Graph;

typedef struct {
    int vertex_id;
    char letter;
} Vertex;

typedef struct {
    int vertex_count;
    Vertex vertices[VERTEX_COUNT];
} VertexList;

Graph create_graph(int vertex_count) {
    Graph graph;
    graph.vertex_count = vertex_count;
    for (int i = 0; i < vertex_count; i++) {
        for (int j = 0; j < vertex_count; j++) {
            graph.adjacency_matrix[i][j] = false;
        }
    }
    return graph;
}

void add_edge(Graph *graph, int vertex_id1, int vertex_id2) {
    graph->adjacency_matrix[vertex_id1][vertex_id2] = true;
}

VertexList create_vertex_list(int vertex_count, char *string) {
    VertexList vertex_list;
    vertex_list.vertex_count = vertex_count;
    for (int i = 0; i < vertex_count; i++) {
        vertex_list.vertices[i].vertex_id = i;
        vertex_list.vertices[i].letter = string[i];
    }
    return vertex_list;
}

bool is_palindrome(Graph graph, VertexList vertex_list, int vertex_count) {
    for (int i = 0; i < vertex_count; i++) {
        for (int j = i + 1; j < vertex_count; j++) {
            if (graph.adjacency_matrix[i][j] && vertex_list.vertices[i].letter != vertex_list.vertices[j].letter) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    char string[] = "Hello, world!";
    int vertex_count = strlen(string);
    Graph graph = create_graph(vertex_count);
    VertexList vertex_list = create_vertex_list(vertex_count, string);
    for (int i = 0; i < vertex_count; i++) {
        for (int j = i + 1; j < vertex_count; j++) {
            if (string[i] == string[j]) {
                add_edge(&graph, i, j);
            }
        }
    }
    bool is_palindrome_result = is_palindrome(graph, vertex_list, vertex_count);
    printf("The string '%s' is %sa palindrome.\n", string, is_palindrome_result ? "" : "not ");
    return 0;
}