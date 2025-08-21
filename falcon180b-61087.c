//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define BORN 3
#define SURVIVE 2
#define DIE_IF_LONELY 1
#define DIE_IF_CROWDED 4

int board[ROWS][COLS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < BORN) {
                    board[i][j] = 0;
                } else if (neighbors > SURVIVE) {
                    board[i][j] = 0;
                } else {
                    board[i][j] = 1;
                }
            } else {
                if (neighbors == BORN) {
                    board[i][j] = 1;
                } else if (neighbors < DIE_IF_LONELY) {
                    board[i][j] = 0;
                } else if (neighbors > DIE_IF_CROWDED) {
                    board[i][j] = 0;
                } else {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int generation = 0;
    while (1) {
        print_board();
        printf("\nGeneration %d\n", generation);
        next_generation();
        generation++;
        getchar();
    }
    return 0;
}