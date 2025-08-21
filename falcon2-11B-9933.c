//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Define the graph structure
typedef struct {
    int vertex;
    int color;
} VertexColor;

// Define the graph size
#define GRAPH_SIZE 8

// Define the adjacency list
VertexColor graph[GRAPH_SIZE];

int main() {
    // Initialize the graph
    for (int i = 0; i < GRAPH_SIZE; i++) {
        graph[i].vertex = i;
        graph[i].color = 0;
    }

    // Add edges to the graph
    graph[0].color = 1;
    graph[1].color = 2;
    graph[2].color = 1;
    graph[3].color = 2;
    graph[4].color = 3;
    graph[5].color = 4;
    graph[6].color = 3;
    graph[7].color = 4;

    // Check for a valid coloring
    for (int i = 0; i < GRAPH_SIZE; i++) {
        if (graph[i].color == 0) {
            int colors[GRAPH_SIZE];
            int used[GRAPH_SIZE];
            int color;

            for (int j = 0; j < GRAPH_SIZE; j++) {
                colors[j] = 0;
                used[j] = 0;
            }

            for (int k = 0; k < GRAPH_SIZE; k++) {
                if (graph[k].color!= 0) {
                    colors[graph[k].color]++;
                }
            }

            for (int l = 0; l < GRAPH_SIZE; l++) {
                if (colors[l] > 0 && used[l] == 0) {
                    color = l;
                    used[l] = 1;
                    for (int m = 0; m < GRAPH_SIZE; m++) {
                        if (graph[m].color == color) {
                            graph[m].color = 0;
                        }
                    }
                }
            }

            if (color == 0) {
                printf("No valid coloring found\n");
                return 1;
            }
        }
    }

    printf("Valid coloring found\n");
    return 0;
}