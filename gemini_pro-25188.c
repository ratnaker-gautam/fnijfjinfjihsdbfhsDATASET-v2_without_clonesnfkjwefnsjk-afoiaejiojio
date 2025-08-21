//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data type
typedef struct {
    char maze[MAZE_WIDTH][MAZE_HEIGHT];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
} maze_t;

// Function to print the maze
void print_maze(maze_t *maze) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            printf("%c", maze->maze[x][y]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze
bool find_path(maze_t *maze, int x, int y) {
    // Check if we have reached the end of the maze
    if (x == maze->end_x && y == maze->end_y) {
        return true;
    }

    // Check if we have hit a wall
    if (maze->maze[x][y] == '#') {
        return false;
    }

    // Mark the current cell as visited
    maze->maze[x][y] = '*';

    // Try all possible directions
    if (find_path(maze, x + 1, y) ||  // Right
        find_path(maze, x - 1, y) ||  // Left
        find_path(maze, x, y + 1) ||  // Down
        find_path(maze, x, y - 1)) {  // Up
        return true;
    }

    // If no path is found, unmark the current cell
    maze->maze[x][y] = ' ';

    // Return false to indicate that no path was found
    return false;
}

// Main function
int main() {
    // Create a maze
    maze_t maze = {
        .maze = {
            "#########"
            "#..#....#"
            "#.#.#...#"
            "#.#.#...#"
            "#.#.#...#"
            "#.#.#...#"
            "#.#.#...#"
            "#.##....#"
            "#########"
        },
        .start_x = 1,
        .start_y = 1,
        .end_x = 8,
        .end_y = 8
    };

    // Print the maze
    printf("Maze:\n");
    print_maze(&maze);

    // Find a path through the maze
    bool path_found = find_path(&maze, maze.start_x, maze.start_y);

    // Print the result
    if (path_found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    // Print the maze with the path marked
    printf("Maze with path marked:\n");
    print_maze(&maze);

    return 0;
}