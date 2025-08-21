//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Number of vertices in the graph
#define V 4

// Graph coloring problem
int graph[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
};

// Colors
int colors[] = {1, 2, 3, 4};

// Number of colors
int num_colors = 4;

// Thread data structure
typedef struct thread_data {
    int vertex;
    int color;
} thread_data;

// Thread function
void* thread_func(void* arg) {
    thread_data* data = (thread_data*) arg;
    int vertex = data->vertex;
    int color = data->color;

    // Try to color the vertex with the given color
    if (is_safe(graph, vertex, color)) {
        graph[vertex][vertex] = color;
    } else {
        // If the color is not safe, try other colors
        for (int i = 0; i < num_colors; i++) {
            if (is_safe(graph, vertex, colors[i])) {
                graph[vertex][vertex] = colors[i];
                break;
            }
        }
    }

    return NULL;
}

// Check if it is safe to color the vertex with the given color
int is_safe(int graph[V][V], int vertex, int color) {
    // Check if any adjacent vertex has the same color
    for (int i = 0; i < V; i++) {
        if (graph[vertex][i] && graph[i][vertex] && graph[i][i] == color) {
            return 0;
        }
    }

    return 1;
}

// Create and run threads
int main() {
    // Create threads
    pthread_t threads[V];
    thread_data data[V];
    for (int i = 0; i < V; i++) {
        data[i].vertex = i;
        data[i].color = colors[i];
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < V; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the colored graph
    for (int i = 0; i < V; i++) {
        printf("Vertex %d: %d\n", i, graph[i][i]);
    }

    return 0;
}