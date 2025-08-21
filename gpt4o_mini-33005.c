//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 5

// Function to display the maze
void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    printf("Current Maze State:\n");
    for (int i = 0; i < MAZE_SIZE; ++i) {
        for (int j = 0; j < MAZE_SIZE; ++j) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a position is valid
int isValidMove(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == '0');
}

// Function to find the maze route using recursion
int findMazeRoute(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    // Check for the exit (bottom-right corner)
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        maze[x][y] = '*'; // Mark the exit with a '*'
        printMaze(maze);
        return 1; // Route found!
    }

    // Check for valid movement
    if (!isValidMove(maze, x, y)) {
        return 0; // Invalid move! 
    }

    // Mark the current position as part of the path
    maze[x][y] = '*'; 

    // Print the current state 
    printMaze(maze);
    
    // Move in all four directions
    if (findMazeRoute(maze, x + 1, y)) return 1; // Down
    if (findMazeRoute(maze, x, y + 1)) return 1; // Right
    if (findMazeRoute(maze, x - 1, y)) return 1; // Up
    if (findMazeRoute(maze, x, y - 1)) return 1; // Left

    // Backtrack
    maze[x][y] = '0'; 
    printMaze(maze);
    return 0; // No route found here!
}

int main() {
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        {'0', '0', '0', '1', '0'},
        {'1', '1', '0', '1', '0'},
        {'0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0'}
    };

    printf("Shocking Maze Route Finder!\n");
    printf("██████████████████████████████\n");
    printMaze(maze);

    if (findMazeRoute(maze, 0, 0)) {
        printf("WOW! We found a route through the maze!\n");
    } else {
        printf("Oh No! No route through the maze was found!\n");
    }

    printf("██████████████████████████████\n");

    return 0;
}