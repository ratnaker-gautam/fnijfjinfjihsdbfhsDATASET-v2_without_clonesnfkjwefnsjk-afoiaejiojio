//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 7

// Create a peaceful array representing a maze
char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'S', '1', '1', '1', '1', '1', '1'},
    {' ' , '0', '0', '0', '1', '0', ' '},
    {'1', '1', '1', '0', '1', '0', '1'},
    {'1', '0', '0', '0', '0', '0', '1'},
    {'1', '1', '1', '1', '1', '1', '1'},
    {' ' , '0', '0', '1', '0', 'G', ' '},
    {'1', '1', '1', '1', '1', '1', '1'}
};

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    printf("\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool findPath(int x, int y) {
    // Base case checks if the current position is out of bounds or is a wall
    if (x < 0 || y < 0 || x >= MAZE_SIZE || y >= MAZE_SIZE || maze[x][y] == '1' || maze[x][y] == '+') {
        return false;
    }

    // Check if this position is the goal
    if (maze[x][y] == 'G') {
        return true;
    }

    // Mark the current cell as part of the path
    maze[x][y] = '+';

    // Explore the possible directions: up, right, down, left
    if (findPath(x - 1, y) || 
        findPath(x, y + 1) || 
        findPath(x + 1, y) || 
        findPath(x, y - 1)) {
        return true;
    }

    // Unmark the cell (backtrack)
    maze[x][y] = '0';
    return false;
}

int main() {
    printf("Welcome to the Serene Maze Route Finder!\n\n");
    printf("Here is the layout of the maze (S is Start, G is Goal, 1 is walls, and 0 is paths):\n");
    printMaze(maze);

    if (findPath(0, 0)) {
        printf("\nPath found to the goal 'G':\n");
    } else {
        printf("\nNo path to the goal exists.\n");
        return 0;
    }

    printMaze(maze);
    
    printf("\nThank you for exploring the maze!\n");
    return 0;
}