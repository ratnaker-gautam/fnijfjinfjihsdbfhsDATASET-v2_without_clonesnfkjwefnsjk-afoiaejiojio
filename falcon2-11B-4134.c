//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 10
#define MAX_COLORS 5

typedef struct {
    int node;
    int color;
} NodeColor;

typedef struct {
    NodeColor nodes[MAX_NODES];
    int num_nodes;
    int num_colors;
} Graph;

Graph create_graph(int num_nodes, int num_colors) {
    Graph graph;
    graph.num_nodes = num_nodes;
    graph.num_colors = num_colors;

    for (int i = 0; i < num_nodes; i++) {
        graph.nodes[i].node = i;
        graph.nodes[i].color = i % num_colors;
    }

    return graph;
}

void print_graph(Graph graph) {
    for (int i = 0; i < graph.num_nodes; i++) {
        printf("%d -> %d\n", graph.nodes[i].node, graph.nodes[i].color);
    }
}

void color_nodes(Graph *graph, int num_colors) {
    int num_uncolored_nodes = graph->num_nodes;
    int current_color = 0;
    int num_colors_used = 0;

    while (num_uncolored_nodes > 0) {
        int uncolored_nodes = 0;

        for (int i = 0; i < graph->num_nodes; i++) {
            if (graph->nodes[i].color == -1) {
                uncolored_nodes++;

                if (uncolored_nodes == 1) {
                    graph->nodes[i].color = current_color;
                    current_color++;
                    num_colors_used++;
                } else {
                    for (int j = 0; j < graph->num_nodes; j++) {
                        if (graph->nodes[j].color == current_color) {
                            graph->nodes[i].color = -1;
                            uncolored_nodes--;
                            break;
                        }
                    }
                }
            }
        }

        num_uncolored_nodes = 0;
        for (int i = 0; i < graph->num_nodes; i++) {
            if (graph->nodes[i].color == -1) {
                num_uncolored_nodes++;
            }
        }
    }

    printf("Total colors used: %d\n", num_colors_used);
}

int main() {
    srand(time(NULL));

    Graph graph = create_graph(MAX_NODES, MAX_COLORS);
    print_graph(graph);

    color_nodes(&graph, MAX_COLORS);
    print_graph(graph);

    return 0;
}