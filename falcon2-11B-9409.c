//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_COLOURS 10

typedef struct {
    int vertex;
    int colour;
} Node;

void add_edge(int u, int v, int weight) {
    // Code to add an edge between vertices u and v with weight weight
}

int main() {
    int n, m;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);
    printf("Enter the number of edges: ");
    scanf("%d", &m);

    // Create an array of Node structures to represent the vertices
    Node vertices[n];
    int i;
    for (i = 0; i < n; i++) {
        vertices[i].vertex = i + 1; // Convert the vertex index to a vertex number
        vertices[i].colour = INT_MAX; // All vertices are initially uncoloured
    }

    // Create an array of Node structures to represent the edges
    Node edges[m];
    int j;
    for (j = 0; j < m; j++) {
        int u, v, w;
        printf("Enter the edges: ");
        scanf("%d%d%d", &u, &v, &w);
        edges[j].vertex = u - 1; // Convert the vertex index to a vertex number
        edges[j].vertex = v - 1; // Convert the vertex index to a vertex number
        edges[j].colour = INT_MAX; // All edges are initially uncoloured
    }

    // Check if a valid colouring exists
    bool valid_colouring = false;
    int colour_count[MAX_COLOURS] = {0}; // Array to count the number of vertices with each colour
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < m; j++) {
            if (vertices[edges[j].vertex].colour == INT_MAX && vertices[i].colour == INT_MAX) {
                vertices[i].colour = j + 1; // Assign the first available colour to the vertex
                vertices[edges[j].vertex].colour = j + 1; // Assign the first available colour to the vertex
                valid_colouring = true; // A valid colouring exists
                break; // No need to check further
            }
        }
        if (valid_colouring) {
            break; // A valid colouring exists
        }
    }

    // If a valid colouring exists, print it
    if (valid_colouring) {
        printf("A valid colouring exists.\n");
        printf("Vertices: ");
        for (i = 0; i < n; i++) {
            if (vertices[i].colour!= INT_MAX) {
                printf("%d", vertices[i].colour);
                colour_count[vertices[i].colour]++;
            }
        }
        printf("\n");
        printf("Edges: ");
        for (j = 0; j < m; j++) {
            if (edges[j].colour!= INT_MAX) {
                printf("%d", edges[j].colour);
                colour_count[edges[j].colour]++;
            }
        }
        printf("\n");
        for (i = 0; i < MAX_COLOURS; i++) {
            printf("%d: %d\n", i, colour_count[i]);
        }
    } else {
        printf("No valid colouring exists.\n");
    }

    return 0;
}