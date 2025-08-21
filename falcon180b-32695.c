//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 9 // Number of vertices
#define MAX_COLOR 8 // Maximum number of colors

// Function to print the graph
void printGraph(int graph[N][N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

// Function to check if two colors are adjacent
bool isAdjacent(int color1, int color2, int graph[N][N], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] == color1 && graph[i][j+1] == color2) {
                return true;
            }
            if (graph[i][j] == color2 && graph[i][j+1] == color1) {
                return true;
            }
        }
    }
    return false;
}

// Function to check if a color can be assigned to a vertex
bool canAssignColor(int color, int vertex, int graph[N][N], int n) {
    for (int i = 0; i < n; i++) {
        if (graph[i][vertex] == color || graph[vertex][i] == color) {
            return false;
        }
        if (isAdjacent(color, graph[i][vertex], graph, n)) {
            return false;
        }
        if (isAdjacent(color, graph[vertex][i], graph, n)) {
            return false;
        }
    }
    return true;
}

// Function to color the graph using backtracking
void colorGraph(int graph[N][N], int n, int color, int assignedColors[N]) {
    int vertex = 0;
    while (vertex < n) {
        if (graph[0][vertex] == 0) {
            for (int i = 1; i <= MAX_COLOR; i++) {
                if (canAssignColor(i, vertex, graph, n)) {
                    graph[0][vertex] = i;
                    assignedColors[vertex] = i;
                    vertex++;
                    if (vertex == n) {
                        return;
                    }
                }
            }
            graph[0][vertex] = 0;
            vertex--;
        } else {
            vertex++;
        }
    }
}

// Function to generate a random graph
void generateGraph(int graph[N][N]) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            graph[i][j] = rand() % MAX_COLOR;
        }
    }
}

// Main function
int main() {
    int graph[N][N], assignedColors[N];
    generateGraph(graph);
    colorGraph(graph, N, 1, assignedColors);
    printf("Colored Graph:\n");
    printGraph(graph, N);
    return 0;
}