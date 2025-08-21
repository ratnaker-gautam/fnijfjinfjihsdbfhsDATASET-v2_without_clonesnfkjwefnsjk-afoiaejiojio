//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the grid
#define INF 999999 // Infinite cost for unreachable cells

typedef struct {
    int x, y;
} Point;

// Directions for movement: up, down, left, right
int rowDir[] = { -1, 1, 0, 0 };
int colDir[] = { 0, 0, -1, 1 };

// A structure to represent the grid
typedef struct {
    int grid[N][N];
    bool visited[N][N];
    int dist[N][N];
} Grid;

// Function to check if a cell is valid (within bounds and not an obstacle)
bool isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N);
}

// Function to initialize the grid
void initializeGrid(Grid *g) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() % 10 < 3) { // Randomly placing obstacles with a 30% chance
                g->grid[i][j] = -1; // -1 represents an obstacle
            } else {
                g->grid[i][j] = 0;  // 0 represents an empty cell
            }
            g->dist[i][j] = INF; // Initialize distance as infinite
            g->visited[i][j] = false; // Mark all cells as unvisited
        }
    }
    // Ensure start and end points are clear
    g->grid[0][0] = 0;  // Start
    g->grid[N-1][N-1] = 0; // End
    g->dist[0][0] = 0; // Distance from start to start is 0
}

// Function to print the grid
void printGrid(Grid *g) {
    printf("Grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (g->grid[i][j] == -1) {
                printf("# "); // Represents an obstacle
            } else {
                printf(". "); // Represents an empty space
            }
        }
        printf("\n");
    }
}

// Function to find the shortest path using Dijkstra's Algorithm
bool dijkstra(Grid *g, Point start, Point end) {
    // Priority queue implementation could be used here, but we are using simple iteration for simplicity
    g->dist[start.x][start.y] = 0;
    
    for (int count = 0; count < N * N; count++) {
        int minDist = INF;
        Point current;

        // Find the next node with the smallest distance that hasn't been visited
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (!g->visited[i][j] && g->dist[i][j] < minDist) {
                    minDist = g->dist[i][j];
                    current.x = i;
                    current.y = j;
                }
            }
        }

        // If we reached the endpoint or have no more nodes to process, break
        if (current.x == end.x && current.y == end.y) {
            return true;
        }
        if (minDist == INF) {
            break; // No reachable nodes left
        }

        // Mark the node as visited
        g->visited[current.x][current.y] = true;

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int newX = current.x + rowDir[i];
            int newY = current.y + colDir[i];

            // Check if the new position is valid
            if (isValid(newX, newY) && g->grid[newX][newY] != -1) {
                // Calculate the new distance
                if (g->dist[current.x][current.y] + 1 < g->dist[newX][newY]) {
                    g->dist[newX][newY] = g->dist[current.x][current.y] + 1;
                }
            }
        }
    }
    return false; // No path found
}

// Function to print the shortest path (distance) from start to end
void printDistance(Grid *g, Point end) {
    printf("Minimum Distance from Start to End: %d\n", g->dist[end.x][end.y]);
}

int main() {
    Grid g;
    Point start = {0, 0};
    Point end = {N-1, N-1};

    // Initialization
    srand(time(NULL));
    initializeGrid(&g);
    printGrid(&g);

    // Execute Dijkstra's Algorithm
    if (dijkstra(&g, start, end)) {
        printDistance(&g, end);
    } else {
        printf("No path exists from Start to End.\n");
    }

    return 0;
}