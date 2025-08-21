//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
// Procedurally Generated Maze Example Program
// by [Your Name]

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

int maze[ROWS][COLS];

void generate_maze(int maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = PATH;
        }
    }

    int start_row = rand() % ROWS;
    int start_col = rand() % COLS;
    int end_row = rand() % ROWS;
    int end_col = rand() % COLS;

    while (start_row == end_row && start_col == end_col) {
        end_row = rand() % ROWS;
        end_col = rand() % COLS;
    }

    maze[start_row][start_col] = START;
    maze[end_row][end_col] = END;

    while (1) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (maze[row][col] == PATH) {
            maze[row][col] = WALL;
        }

        if (maze[start_row][start_col] == START && maze[end_row][end_col] == END) {
            break;
        }
    }
}

void print_maze(int maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_maze(maze);
    print_maze(maze);

    return 0;
}