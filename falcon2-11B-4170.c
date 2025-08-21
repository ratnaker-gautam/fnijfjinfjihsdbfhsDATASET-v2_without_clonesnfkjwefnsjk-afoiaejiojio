//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ROWS 10
#define MAX_COLS 10

bool grid[MAX_ROWS][MAX_COLS];

void init_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = false;
        }
    }
}

void print_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_robot(int start_row, int start_col, int end_row, int end_col) {
    if (start_row == end_row && start_col == end_col) {
        printf("Robot reached the end position!\n");
    } else if (start_row > end_row) {
        printf("Robot moved down.\n");
        move_robot(start_row - 1, start_col, end_row, end_col);
    } else if (start_row < end_row) {
        printf("Robot moved up.\n");
        move_robot(start_row + 1, start_col, end_row, end_col);
    } else if (start_col > end_col) {
        printf("Robot moved right.\n");
        move_robot(start_row, start_col - 1, end_row, end_col);
    } else if (start_col < end_col) {
        printf("Robot moved left.\n");
        move_robot(start_row, start_col + 1, end_row, end_col);
    } else {
        printf("Robot reached the end position!\n");
    }
}

int main() {
    int start_row[2] = {0, 0};
    int end_row[2] = {3, 3};
    int start_col[2] = {0, 4};
    int end_col[2] = {3, 1};

    init_grid();

    print_grid();

    move_robot(start_row[0], start_col[0], end_row[0], end_col[0]);

    return 0;
}