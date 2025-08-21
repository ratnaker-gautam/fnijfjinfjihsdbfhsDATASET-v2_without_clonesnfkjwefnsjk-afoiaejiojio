//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

#define WALL 'X'
#define PATH '*'
#define START 'S'
#define END 'E'

// Function to generate a random maze
void generate_maze(char maze[MAX_ROWS][MAX_COLS]) {
    int rows = MAX_ROWS;
    int cols = MAX_COLS;
    int start_row, start_col, end_row, end_col;

    // Initialize maze with walls
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = WALL;
        }
    }

    // Randomly select a starting and ending point
    do {
        start_row = rand() % rows;
        start_col = rand() % cols;
        end_row = rand() % rows;
        end_col = rand() % cols;
    } while (start_row == end_row || start_col == end_col || start_row == start_col || end_row == end_col);

    // Create a path from start to end
    maze[start_row][start_col] = START;
    maze[end_row][end_col] = END;
    for (int i = start_row; i <= end_row; i++) {
        for (int j = start_col; j <= end_col; j++) {
            if (i == start_row && j == start_col) {
                maze[i][j] = PATH;
            } else if (i == end_row && j == end_col) {
                maze[i][j] = PATH;
            } else {
                maze[i][j] = WALL;
            }
        }
    }
}

// Function to print the maze
void print_maze(char maze[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[MAX_ROWS][MAX_COLS];
    srand(time(NULL));
    generate_maze(maze);
    print_maze(maze);
    return 0;
}