//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// The maze represented as a 2D array of characters
char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The path taken by the algorithm, represented as a 2D array of characters
char path[MAZE_SIZE][MAZE_SIZE];

// Function to print the maze
void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze
bool find_path(int x, int y) {
    // If we have reached the end of the maze, return true
    if (x == END_X && y == END_Y) {
        return true;
    }

    // If the current cell is not a space, return false
    if (maze[x][y] != ' ') {
        return false;
    }

    // Mark the current cell as visited
    path[x][y] = '*';

    // Try to find a path from the current cell in all four directions
    if (find_path(x + 1, y) || find_path(x - 1, y) ||
        find_path(x, y + 1) || find_path(x, y - 1)) {
        return true;
    }

    // If no path was found, backtrack by marking the current cell as unvisited
    path[x][y] = ' ';

    // Return false to indicate that no path was found
    return false;
}

int main() {
    // Initialize the path array to all spaces
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            path[i][j] = ' ';
        }
    }

    // Print the original maze
    printf("Original maze:\n");
    print_maze();

    // Find a path through the maze
    if (find_path(START_X, START_Y)) {
        // Print the maze with the path marked
        printf("\nMaze with path:\n");
        print_maze();
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}