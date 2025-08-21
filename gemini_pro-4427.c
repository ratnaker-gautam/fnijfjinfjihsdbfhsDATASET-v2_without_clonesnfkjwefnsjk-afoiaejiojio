//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
// Linus Torvalds be like:
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define GRID_SIZE 10

int grid[GRID_SIZE][GRID_SIZE];
bool visited[GRID_SIZE][GRID_SIZE];
int path[GRID_SIZE * GRID_SIZE];
int path_length;

// Find the next unvisited neighbor of the given cell in the given direction
int find_neighbor(int x, int y, int dx, int dy) {
    int nx = x + dx;
    int ny = y + dy;
    if (nx < 0 || ny < 0 || nx >= GRID_SIZE || ny >= GRID_SIZE) {
        return -1; // Out of bounds
    } else if (visited[nx][ny]) {
        return -1; // Already visited
    } else if (grid[nx][ny] == 1) {
        return -1; // Wall
    } else {
        return nx * GRID_SIZE + ny;
    }
}

// Recursive function to find a path from the start to the end of the grid
bool find_path(int x, int y, int end_x, int end_y) {
    if (x == end_x && y == end_y) {
        return true;
    } else {
        visited[x][y] = true;
        path[path_length++] = x * GRID_SIZE + y;

        // Try all four directions
        int nx, ny;
        if ((nx = find_neighbor(x, y, 1, 0)) != -1 && find_path(nx, ny, end_x, end_y)) {
            return true;
        } else if ((nx = find_neighbor(x, y, -1, 0)) != -1 && find_path(nx, ny, end_x, end_y)) {
            return true;
        } else if ((ny = find_neighbor(x, y, 0, 1)) != -1 && find_path(x, ny, end_x, end_y)) {
            return true;
        } else if ((ny = find_neighbor(x, y, 0, -1)) != -1 && find_path(x, ny, end_x, end_y)) {
            return true;
        }

        // No path found, backtrack
        path_length--;
        visited[x][y] = false;
        return false;
    }
}

int main() {
    // Initialize the grid and the visited array
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
            visited[i][j] = false;
        }
    }

    // Set up the walls
    grid[1][2] = 1;
    grid[2][2] = 1;
    grid[3][2] = 1;
    grid[4][2] = 1;
    grid[5][2] = 1;

    // Find the path from the start to the end
    if (find_path(0, 0, GRID_SIZE - 1, GRID_SIZE - 1)) {
        // Print the path
        for (int i = 0; i < path_length; i++) {
            printf("%d %d\n", path[i] / GRID_SIZE, path[i] % GRID_SIZE);
        }
    } else {
        printf("No path found.\n");
    }

    return 0;
}