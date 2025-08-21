//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions and contents
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'}
};

// Define the starting and ending coordinates
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Function to print the maze
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze using a depth-first search
int find_path(int x, int y) {
    // Check if we have reached the end of the maze
    if (x == end_x && y == end_y) {
        return 1;
    }

    // Mark the current cell as visited
    maze[y][x] = 'V';

    // Try all possible moves from the current cell
    if (maze[y][x + 1] != '#' && find_path(x + 1, y)) {
        return 1;
    }
    if (maze[y][x - 1] != '#' && find_path(x - 1, y)) {
        return 1;
    }
    if (maze[y + 1][x] != '#' && find_path(x, y + 1)) {
        return 1;
    }
    if (maze[y - 1][x] != '#' && find_path(x, y - 1)) {
        return 1;
    }

    // If no valid moves were found, backtrack by marking the current cell as unvisited
    maze[y][x] = '.';

    // Return failure
    return 0;
}

int main() {
    // Print the original maze
    printf("Original maze:\n");
    print_maze();

    // Find a path through the maze
    if (find_path(start_x, start_y)) {
        printf("\nPath found:\n");
        print_maze();
    } else {
        printf("\nNo path found.\n");
    }

    return 0;
}