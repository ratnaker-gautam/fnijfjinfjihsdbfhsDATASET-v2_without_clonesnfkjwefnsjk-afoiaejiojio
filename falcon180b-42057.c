//Falcon-180B DATASET v1.0 Category: Educational ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

void generate_maze(char maze[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            maze[row][col] = rand() % 2? '.' : '#';
        }
    }
}

void print_maze(const char maze[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            printf("%c", maze[row][col]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[MAX_ROWS][MAX_COLS];
    generate_maze(maze);

    int start_row, start_col;
    do {
        start_row = rand() % MAX_ROWS;
        start_col = rand() % MAX_COLS;
    } while (maze[start_row][start_col]!= '#');

    int end_row, end_col;
    do {
        end_row = rand() % MAX_ROWS;
        end_col = rand() % MAX_COLS;
    } while (maze[end_row][end_col]!= '#');

    maze[start_row][start_col] = 'S';
    maze[end_row][end_col] = 'E';

    print_maze(maze);

    return 0;
}