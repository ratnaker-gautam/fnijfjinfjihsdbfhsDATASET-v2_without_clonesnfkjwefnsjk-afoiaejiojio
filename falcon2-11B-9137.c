//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int vertex;
    int color;
} Vertex;

typedef struct {
    Vertex vertices[100];
    int num_vertices;
} Graph;

int is_color_valid(int color, int vertex, Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        if (graph->vertices[i].vertex == vertex && graph->vertices[i].color == color) {
            return 0;
        }
    }
    return 1;
}

void print_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("Vertex %d: (%d, %d)\n", i, graph->vertices[i].vertex, graph->vertices[i].color);
    }
}

void swap_colors(int* color1, int* color2) {
    int temp = *color1;
    *color1 = *color2;
    *color2 = temp;
}

void color_graph(Graph* graph, int num_colors) {
    for (int i = 0; i < graph->num_vertices; i++) {
        graph->vertices[i].color = i % num_colors;
    }
    int color_count[num_colors];
    for (int i = 0; i < graph->num_vertices; i++) {
        color_count[graph->vertices[i].color]++;
    }
    int max_color_count = INT_MIN;
    int max_color = -1;
    for (int i = 0; i < num_colors; i++) {
        if (color_count[i] > max_color_count) {
            max_color_count = color_count[i];
            max_color = i;
        }
    }
    int num_iterations = graph->num_vertices;
    while (num_iterations > 0) {
        int num_uncolored = 0;
        for (int i = 0; i < graph->num_vertices; i++) {
            if (graph->vertices[i].color == -1) {
                num_uncolored++;
            }
        }
        if (num_uncolored == 0) {
            break;
        }
        int color = max_color;
        for (int i = 0; i < graph->num_vertices; i++) {
            if (graph->vertices[i].color == -1 && is_color_valid(color, graph->vertices[i].vertex, graph)) {
                graph->vertices[i].color = color;
                num_iterations--;
            }
        }
        if (num_iterations == 0) {
            break;
        }
        int temp_color = max_color;
        max_color = (max_color + 1) % num_colors;
        for (int i = 0; i < graph->num_vertices; i++) {
            if (graph->vertices[i].color == temp_color && is_color_valid(max_color, graph->vertices[i].vertex, graph)) {
                swap_colors(&graph->vertices[i].color, &max_color);
                num_iterations--;
            }
        }
    }
}

int main() {
    Graph graph;
    graph.num_vertices = 8;
    graph.vertices[0].vertex = 0;
    graph.vertices[0].color = 0;
    graph.vertices[1].vertex = 1;
    graph.vertices[1].color = 2;
    graph.vertices[2].vertex = 2;
    graph.vertices[2].color = 3;
    graph.vertices[3].vertex = 3;
    graph.vertices[3].color = 4;
    graph.vertices[4].vertex = 4;
    graph.vertices[4].color = 5;
    graph.vertices[5].vertex = 5;
    graph.vertices[5].color = 6;
    graph.vertices[6].vertex = 6;
    graph.vertices[6].color = 7;
    graph.vertices[7].vertex = 7;
    graph.vertices[7].color = 8;
    color_graph(&graph, 8);
    print_graph(&graph);
    return 0;
}