//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROP_RATE 0.5
#define POROSITY_THRESHOLD 0.3

int maze[ROWS][COLS];
int num_dropped = 0;
int num_connected = 0;

void init_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }
}

void display_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid_cell(int row, int col) {
    return (row >= 0 && row < ROWS && col >= 0 && col < COLS);
}

int count_connected_cells() {
    int count = 0;
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                count += 1;
            }
        }
    }
    return count;
}

void drop_water(int row, int col) {
    if (is_valid_cell(row, col) && maze[row][col] == 0) {
        num_dropped += 1;
        maze[row][col] = 1;
        if (count_connected_cells() > num_dropped * POROSITY_THRESHOLD) {
            num_connected += 1;
        }
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 100 < DROP_RATE * 100) {
                drop_water(i, j);
            }
        }
    }
    display_maze();
    printf("Num Dropped: %d\n", num_dropped);
    printf("Num Connected: %d\n", num_connected);
    return 0;
}