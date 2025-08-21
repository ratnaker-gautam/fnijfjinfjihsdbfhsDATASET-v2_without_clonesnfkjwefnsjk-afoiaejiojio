//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define BOARD_SIZE (ROWS * COLS)
#define EMPTY_CELL 0
#define LIVE_CELL 1

int board[BOARD_SIZE];

void print_board(void) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i * COLS + j] == LIVE_CELL) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void randomize_board(void) {
    srand(time(0));
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i * COLS + j] = rand() % 2;
        }
    }
}

void next_generation(void) {
    int i, j, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && board[(i - 1) * COLS + j] == LIVE_CELL) {
                count++;
            }
            if (i < ROWS - 1 && board[(i + 1) * COLS + j] == LIVE_CELL) {
                count++;
            }
            if (j > 0 && board[i * COLS + (j - 1)] == LIVE_CELL) {
                count++;
            }
            if (j < COLS - 1 && board[i * COLS + (j + 1)] == LIVE_CELL) {
                count++;
            }
            if (board[i * COLS + j] == LIVE_CELL && count < 2) {
                board[i * COLS + j] = EMPTY_CELL;
            } else if (board[i * COLS + j] == EMPTY_CELL && count == 3) {
                board[i * COLS + j] = LIVE_CELL;
            }
        }
    }
}

int main(void) {
    int i, j;
    randomize_board();
    printf("Initial board:\n");
    print_board();
    for (i = 0; i < 10; i++) {
        next_generation();
        printf("Board after %d generations:\n", i + 1);
        print_board();
    }
    return 0;
}