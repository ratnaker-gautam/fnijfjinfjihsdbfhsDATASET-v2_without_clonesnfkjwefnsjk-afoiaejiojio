//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION 200

int board[ROWS][COLS];
int next_board[ROWS][COLS];
int count = 0;

void init_board(void) {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int r = rand() % 2;
            board[i][j] = r;
        }
    }
}

void print_board(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int r = 0;

            if (board[i][j] == 1) {
                r = 1;
            }

            int neighbors = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }

            if (neighbors < 2) {
                r = 0;
            } else if (neighbors > 3) {
                r = 0;
            }

            next_board[i][j] = r;
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main(void) {
    init_board();

    while (count < 10) {
        print_board();
        printf("Generation %d\n", count + 1);
        next_generation();
        count++;
        sleep(1);
    }

    return 0;
}