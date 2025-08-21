//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define SIZE 9
#define BOARD_SIZE (SIZE * SIZE)
#define MAX_TRIES 1000
#define TRUE 1
#define FALSE 0

int board[BOARD_SIZE];
int value;
int tries;

void init_board(void) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = 0;
    }
}

void print_board(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i * SIZE + j]);
        }
        printf("\n");
    }
}

int is_valid_row(int row, int value) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row * SIZE + i] == value) {
            return FALSE;
        }
    }
    return TRUE;
}

int is_valid_col(int col, int value) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i * SIZE + col] == value) {
            return FALSE;
        }
    }
    return TRUE;
}

int is_valid_box(int row, int col, int value) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if ((i == row && j == col) ||
                (i / SIZE == row / SIZE && j / SIZE == col / SIZE)) {
                if (board[i * SIZE + j] == value) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

int is_valid_value(int row, int col, int value) {
    return is_valid_row(row, value) && is_valid_col(col, value) && is_valid_box(row - row % SIZE, col - col % SIZE, value);
}

void fill_board(void) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 9 + 1;
    }
}

int main(void) {
    init_board();
    fill_board();
    print_board();

    int row, col;
    scanf("%d %d", &row, &col);

    while (tries < MAX_TRIES) {
        value = rand() % 9 + 1;
        if (is_valid_value(row, col, value)) {
            board[row * SIZE + col] = value;
            tries++;
            if (tries == BOARD_SIZE) {
                print_board();
                printf("Solved in %d tries!\n", tries);
                return 0;
            }
        } else {
            tries++;
        }
    }

    printf("Failed to solve in %d tries.\n", MAX_TRIES);
    return 1;
}