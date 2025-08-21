//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

// Function prototypes
void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]);
bool isSafe(int x, int y, char maze[MAZE_SIZE][MAZE_SIZE]);
bool findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]);

int main() {
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        {'S', '0', '1', '0', '0', '0', '1', '0', '0', '0'},
        {'1', '1', '0', '1', '1', '0', '1', '1', '1', '0'},
        {'0', '0', '0', '1', '0', '0', '0', '1', '1', '0'},
        {'0', '1', '1', '1', '0', '1', '1', '1', '0', '0'},
        {'0', '0', '0', '0', '0', '1', '0', '0', '0', '1'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '0', '0'},
        {'0', '0', '0', '0', '0', '0', '1', '1', '0', '1'},
        {'1', '1', '1', '1', '1', '0', '0', '0', '0', '1'},
        {'0', '0', '0', '0', '1', '1', '1', '1', '0', '0'},
        {'0', '1', '1', '1', '0', '0', '0', '1', 'E', '1'}
    };

    int solution[MAZE_SIZE][MAZE_SIZE] = {0};

    if (findPath(maze, 0, 0, solution)) {
        printf("Path found:\n");
        printMaze(maze);
        for (int i = 0; i < MAZE_SIZE; i++) {
            for (int j = 0; j < MAZE_SIZE; j++) {
                if (solution[i][j] == 1) {
                    printf("X ");
                } else if (maze[i][j] == '1') {
                    printf("1 ");
                } else {
                    printf("  ");
                }
            }
            printf("\n");
        }
    } else {
        printf("No path found!\n");
    }

    return 0;
}

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y, char maze[MAZE_SIZE][MAZE_SIZE]) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] != '1');
}

bool findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]) {
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) { // Reach the end
        solution[x][y] = 1; // Mark the cell as part of the solution path
        return true;
    }

    if (isSafe(x, y, maze)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Moving in each direction
        if (findPath(maze, x + 1, y, solution)) return true; // Down
        if (findPath(maze, x, y + 1, solution)) return true; // Right
        if (findPath(maze, x - 1, y, solution)) return true; // Up
        if (findPath(maze, x, y - 1, solution)) return true; // Left

        // Backtrack if no direction is found
        solution[x][y] = 0; // Unmark this cell
        return false;
    }
    return false;
}