//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Create a 2D maze representing an entrance and an exit
char maze[][5] = {
    {' ', ' ', ' ', ' ', ' '},
    {' ', '#', ' ', '#', ' '},
    {' ', '#', ' ', '#', ' '},
    {' ', '#', ' ', '#', ' '},
    {' ', ' ', ' ', ' ', ' '}
};

// Define the starting and ending coordinates
int start_row = 0, start_col = 0;
int end_row = 4, end_col = 4;

// Function to print the maze
void print_maze() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function for maze traversal
int find_path(int row, int col) {
    // Check for exit
    if ((row == end_row) && (col == end_col)) {
        return 1;
    }

    // Validate current position
    if ((row < 0) || (row >= 5) || (col < 0) || (col >= 5) || (maze[row][col] == '#')) {
        return 0;
    }

    // Mark current position as visited
    maze[row][col] = 'V';

    // Recursively explore possible paths
    int north = find_path(row - 1, col);
    int east = find_path(row, col + 1);
    int south = find_path(row + 1, col);
    int west = find_path(row, col - 1);

    // Remove the mark for current position
    maze[row][col] = ' ';

    // Return true if any path leads to the exit
    return (north || east || south || west);
}

int main() {
    // Introduce the maze and its dimensions
    printf("Behold the mystifying maze, a labyrinth of possibilities:\n\n");
    print_maze();
    printf("\n");

    // Guide the adventurer through the maze from start to finish
    if (find_path(start_row, start_col)) {
        printf("Huzzah! The valiant adventurer has found their way out of the maze.\n\n");
        print_maze();
    } else {
        printf("Alas, the maze remains unconquered. No path leads to freedom.\n\n");
    }

    return 0;
}