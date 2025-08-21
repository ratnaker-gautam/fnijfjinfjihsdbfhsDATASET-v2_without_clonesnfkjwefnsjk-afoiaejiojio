//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define SIZE 10
#define OBSTACLE 'X'
#define PATH '.'
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Point;

char grid[SIZE][SIZE];
bool visited[SIZE][SIZE];
Point path[SIZE * SIZE];
int path_index = 0;

// Function to create a grid
void create_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = PATH; // Fill the grid with paths
            visited[i][j] = false; // Mark all cells as unvisited
        }
    }
    grid[0][0] = START; // Marking starting point
    grid[SIZE - 1][SIZE - 1] = END; // Marking ending point

    // Add some obstacles at random locations
    for (int i = 1; i < SIZE - 1; i++) {
        for (int j = 1; j < SIZE - 1; j++) {
            if (rand() % 4 == 0) {
                grid[i][j] = OBSTACLE;
            }
        }
    }
}

// Function to print the grid
void print_grid() {
    printf("Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Check if the cell is valid for exploration
bool is_valid(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && 
            grid[x][y] != OBSTACLE && !visited[x][y]);
}

// DFS to find the path
bool dfs(int x, int y) {
    if (x == SIZE - 1 && y == SIZE - 1) { // Reached the end
        path[path_index++] = (Point){x, y};
        return true;
    }

    if (!is_valid(x, y)) return false;

    visited[x][y] = true; // Mark as visited
    path[path_index++] = (Point){x, y}; // Save current path

    // Try moving in all four directions
    if (dfs(x + 1, y) || dfs(x, y + 1) || dfs(x - 1, y) || dfs(x, y - 1)) {
        return true;
    }

    path_index--; // Backtrack if not found
    return false;
}

// Function to display the found path
void display_path() {
    printf("Path found:\n");
    for (int i = 0; i < path_index; i++) {
        printf("-> (%d, %d) ", path[i].x, path[i].y);
    }
    printf("\nUgh! What a journey! I think I lost some weight going through that maze!\n");
}

int main(void) {
    create_grid();
    print_grid();

    if (dfs(0, 0)) {
        display_path();
    } else {
        printf("No path found! I feel like a lost snail trying to find its shell! 🐌\n");
    }

    return 0;
}