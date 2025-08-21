//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform a breadth-first search on the graph
void bfs(int graph[100][100], int visited[100], int n, int start) {
    int queue[100];
    int front = 0;
    int rear = 0;
    int color[100];

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int v = queue[front++];

        for (int i = 0; i < n; i++) {
            if (graph[v][i] &&!visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

// Function to find a valid coloring for the graph
int find_coloring(int graph[100][100], int n) {
    int visited[100] = {0};
    int color[100] = {0};

    for (int i = 0; i < n; i++) {
        bfs(graph, visited, n, i);
    }

    for (int i = 0; i < n; i++) {
        if (!visited[i] || color[i] == -1) {
            color[i] = 0;
            for (int j = 0; j < n; j++) {
                if (graph[i][j] && color[j] == -1) {
                    color[j] = 1 - color[i];
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (color[i] == -1) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int graph[100][100] = {
        {1, 1, 0, 1, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 1, 1, 0},
        {1, 1, 1, 1, 0},
        {0, 1, 0, 0, 1}
    };
    int n = 5;

    if (find_coloring(graph, n)) {
        printf("Graph is properly colored.\n");
    } else {
        printf("Graph is not properly colored.\n");
    }

    return 0;
}