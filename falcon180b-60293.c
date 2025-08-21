//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int count = 0;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = 0;
            if (i > 0 && board[i - 1][j] == ALIVE) {
                neighbors++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == ALIVE) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == ALIVE) {
                neighbors++;
            }
            if (j < COLS - 1 && board[i][j + 1] == ALIVE) {
                neighbors++;
            }
            if (neighbors == 3) {
                new_board[i][j] = ALIVE;
            } else if (neighbors == 2 && board[i][j] == ALIVE) {
                new_board[i][j] = ALIVE;
            } else {
                new_board[i][j] = DEAD;
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    init_board();
    while (1) {
        print_board();
        next_generation();
        if (count % 100 == 0) {
            printf("Generation %d\n", count);
        }
        count++;
    }
    return 0;
}