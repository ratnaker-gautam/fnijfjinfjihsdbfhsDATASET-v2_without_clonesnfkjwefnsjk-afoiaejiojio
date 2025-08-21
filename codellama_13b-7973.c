//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
/*
 * A procedurally generated maze example program in a safe style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL_CHAR '#'
#define SPACE_CHAR ' '
#define MAX_ROWS 20
#define MAX_COLS 20

// Maze generation functions
void generateMaze(char maze[MAX_ROWS][MAX_COLS]);
void addWall(char maze[MAX_ROWS][MAX_COLS], int row, int col);
void addSpace(char maze[MAX_ROWS][MAX_COLS], int row, int col);

int main() {
    char maze[MAX_ROWS][MAX_COLS];

    srand(time(NULL));

    // Generate the maze
    generateMaze(maze);

    // Print the maze
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            printf("%c", maze[row][col]);
        }
        printf("\n");
    }

    return 0;
}

void generateMaze(char maze[MAX_ROWS][MAX_COLS]) {
    // Initialize the maze with walls
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            addWall(maze, row, col);
        }
    }

    // Remove walls to create a maze
    int row = 0;
    int col = 0;
    while (row < MAX_ROWS && col < MAX_COLS) {
        if (rand() % 2 == 0) {
            addSpace(maze, row, col);
            row++;
        } else {
            addSpace(maze, row, col);
            col++;
        }
    }
}

void addWall(char maze[MAX_ROWS][MAX_COLS], int row, int col) {
    maze[row][col] = WALL_CHAR;
}

void addSpace(char maze[MAX_ROWS][MAX_COLS], int row, int col) {
    maze[row][col] = SPACE_CHAR;
}