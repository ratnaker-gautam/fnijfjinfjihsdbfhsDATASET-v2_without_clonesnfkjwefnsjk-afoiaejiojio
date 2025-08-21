//MISTRAL-7B DATASET v1.0 Category: Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 100

typedef struct {
    int adjacencies[MAX_VERTICES];
    int num_adjacencies;
} GraphNode;

GraphNode graph[MAX_VERTICES];
int shortest_path_length[MAX_VERTICES];
int visited[MAX_VERTICES];

void add_edge(int src, int dest) {
    graph[src].adjacencies[graph[src].num_adjacencies] = dest;
    graph[src].num_adjacencies++;
    graph[dest].adjacencies[graph[dest].num_adjacencies] = src;
    graph[dest].num_adjacencies++;
}

void depth_first_search(int src, int dest, int parent) {
    visited[src] = 1;
    shortest_path_length[src] = shortest_path_length[parent] + 1;

    for (int i = 0; i < graph[src].num_adjacencies; i++) {
        int curr = graph[src].adjacencies[i];
        if (visited[curr] == 0) {
            depth_first_search(curr, dest, src);
            if (curr == dest) {
                print_path(src, dest);
                printf("Total edges traversed: %d\n", shortest_path_length[src]);
                exit(0);
            }
        } else if (curr != parent) {
            if (shortest_path_length[curr] < shortest_path_length[src]) {
                shortest_path_length[src] = shortest_path_length[curr];
            }
        }
    }
}

void print_path(int src, int dest) {
    int back_ptr = src;
    printf("%d <- ", dest);
    while (back_ptr != -1) {
        printf("%d ", back_ptr);
        back_ptr = graph[back_ptr].adjacencies[back_ptr == 0 ? graph[back_ptr].num_adjacencies - 1 : back_ptr - 1];
    }
}

int main() {
    int num_vertices, num_edges;
    scanf("%d %d", &num_vertices, &num_edges);

    for (int i = 0; i < num_vertices; i++) {
        graph[i].num_adjacencies = 0;
        shortest_path_length[i] = INT_MAX;
        visited[i] = 0;
    }

    for (int i = 0; i < num_edges; i++) {
        int src, dest;
        scanf("%d %d", &src, &dest);
        add_edge(src, dest);
    }

    int src, dest;
    scanf("%d %d", &src, &dest);
    depth_first_search(src, dest, -1);

    return 0;
}