//Falcon-180B DATASET v1.0 Category: Educational ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 20

int main() {
    int maze[MAX_ROWS][MAX_COLS];
    int player_row, player_col, exit_row, exit_col;
    int num_rows, num_cols, num_exits;
    int i, j;

    // initialize maze with walls
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            maze[i][j] = 1;
        }
    }

    // generate random maze
    srand(time(NULL));
    num_rows = rand() % (MAX_ROWS - 2) + 1;
    num_cols = rand() % (MAX_COLS - 2) + 1;
    num_exits = rand() % (num_rows * num_cols) + 1;

    for (i = 0; i < num_rows; i++) {
        for (j = 0; j < num_cols; j++) {
            if (i == 0 || i == num_rows - 1 || j == 0 || j == num_cols - 1) {
                maze[i][j] = 0;
            }
        }
    }

    for (i = 0; i < num_exits; i++) {
        do {
            player_row = rand() % num_rows;
            player_col = rand() % num_cols;
        } while (maze[player_row][player_col] == 0);

        maze[player_row][player_col] = 2;

        do {
            exit_row = rand() % num_rows;
            exit_col = rand() % num_cols;
        } while (maze[exit_row][exit_col] == 0);

        maze[exit_row][exit_col] = 3;
    }

    printf("Maze generated:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (maze[i][j] == 1) {
                printf("# ");
            } else if (maze[i][j] == 2) {
                printf("@ ");
            } else if (maze[i][j] == 3) {
                printf("E ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}