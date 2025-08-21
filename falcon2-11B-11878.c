//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

void print_maze(int maze[WIDTH][HEIGHT]);
int generate_maze(int maze[WIDTH][HEIGHT]);

int main() {
    int maze[WIDTH][HEIGHT] = {0};

    srand(time(NULL));
    int maze_size = generate_maze(maze);

    print_maze(maze);
    return 0;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    int row, col;
    for (row = 0; row < WIDTH; row++) {
        for (col = 0; col < HEIGHT; col++) {
            printf("%d ", maze[row][col]);
        }
        printf("\n");
    }
}

int generate_maze(int maze[WIDTH][HEIGHT]) {
    int row, col;
    int start_row = rand() % WIDTH;
    int start_col = rand() % HEIGHT;
    int end_row = rand() % WIDTH;
    int end_col = rand() % HEIGHT;

    maze[start_row][start_col] = 1;
    maze[end_row][end_col] = 2;

    for (row = 0; row < WIDTH; row++) {
        for (col = 0; col < HEIGHT; col++) {
            if (maze[row][col] == 0) {
                if (row == start_row && col == start_col) {
                    maze[row][col] = 1;
                } else if (row == end_row && col == end_col) {
                    maze[row][col] = 2;
                } else if (row == start_row && col == end_col) {
                    maze[row][col] = 1;
                } else if (row == end_row && col == start_col) {
                    maze[row][col] = 1;
                } else {
                    maze[row][col] = 0;
                }
            }
        }
    }

    return 1;
}