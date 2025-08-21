//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

static int grid[MAX_ROWS][MAX_COLS];

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (grid[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void rotate_grid() {
    int temp[MAX_ROWS][MAX_COLS];
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            temp[i][j] = grid[MAX_ROWS - j - 1][i];
        }
    }
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            grid[i][j] = temp[i][j];
        }
    }
}

int main() {
    init_grid();
    int choice;
    do {
        printf("1. Print Grid\n2. Rotate Grid\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                print_grid();
                break;
            case 2:
                rotate_grid();
                printf("Grid rotated.\n");
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);
    return 0;
}