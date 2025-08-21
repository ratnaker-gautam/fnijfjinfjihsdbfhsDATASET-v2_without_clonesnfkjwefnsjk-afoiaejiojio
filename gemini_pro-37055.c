//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define ROWS 5
#define COLS 5

// Define the maze data structure
typedef struct {
    int data;
    int visited;
} cell_t;

// Define the maze
cell_t maze[ROWS][COLS] = {
    {1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1}
};

// Define the directions to explore
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

// Function to print the maze
void print_maze(cell_t maze[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", maze[i][j].data);
        }
        printf("\n");
    }
}

// Recursive function to find a path through the maze
int find_path(cell_t maze[][COLS], int x, int y, int end_x, int end_y) {
    // Check if we have reached the end of the maze
    if (x == end_x && y == end_y) {
        return 1;
    }

    // Mark the current cell as visited
    maze[x][y].visited = 1;

    // Explore all possible directions
    for (int i = 0; i < 4; i++) {
        int next_x = x + dx[i];
        int next_y = y + dy[i];

        // Check if the next cell is valid and has not been visited
        if (next_x >= 0 && next_x < ROWS && next_y >= 0 && next_y < COLS && !maze[next_x][next_y].visited && maze[next_x][next_y].data != 1) {
            // Recursively explore the next cell
            if (find_path(maze, next_x, next_y, end_x, end_y)) {
                return 1;
            }
        }
    }

    // Unmark the current cell as visited
    maze[x][y].visited = 0;

    // No path was found
    return 0;
}

int main() {
    // Print the original maze
    printf("Original maze:\n");
    print_maze(maze);

    // Find a path through the maze
    int path_found = find_path(maze, 0, 0, ROWS - 1, COLS - 1);

    // Print the path
    if (path_found) {
        printf("\nPath found:\n");
        print_maze(maze);
    } else {
        printf("\nNo path found.\n");
    }

    return 0;
}