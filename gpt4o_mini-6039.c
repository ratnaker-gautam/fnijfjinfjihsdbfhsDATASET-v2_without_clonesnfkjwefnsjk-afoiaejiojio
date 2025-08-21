//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: medieval
#include <stdio.h>
#include <stdbool.h>

#define SIZE 8

void printMaze(char maze[SIZE][SIZE]);
bool findPath(char maze[SIZE][SIZE], int x, int y);
bool isSafe(char maze[SIZE][SIZE], int x, int y);

int main() {
    char maze[SIZE][SIZE] = {
        {'S', '1', '1', '1', '0', '0', '0', '0'},
        {'0', '0', '1', '1', '1', '1', '0', '1'},
        {'0', '1', '1', '0', '0', '0', '0', '1'},
        {'0', '1', '0', '1', '1', '1', '0', '1'},
        {'0', '0', '0', '0', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '0', '0', '0', '0'},
        {'0', '0', '0', '1', '1', '1', '1', 'E'},
        {'0', '1', '0', '0', '0', '0', '0', '0'},
    };

    printf("The maze we must traverse:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("\nA valiant knight has found a path through the labyrinth!\n");
    } else {
        printf("\nAlas! The path remains elusive!\n");
    }

    return 0;
}

void printMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool findPath(char maze[SIZE][SIZE], int x, int y) {
    if (maze[x][y] == 'E') {
        return true; // Exit found
    }

    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the path
        maze[x][y] = '*'; // Mark the path

        // Move in the four possible directions
        if (findPath(maze, x + 1, y)) return true; // Down
        if (findPath(maze, x - 1, y)) return true; // Up
        if (findPath(maze, x, y + 1)) return true; // Right
        if (findPath(maze, x, y - 1)) return true; // Left

        // Unmark the cell (backtrack)
        maze[x][y] = '0';
    }

    return false; // No path found from this cell
}

bool isSafe(char maze[SIZE][SIZE], int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && (maze[x][y] == '0' || maze[x][y] == 'E'));
}