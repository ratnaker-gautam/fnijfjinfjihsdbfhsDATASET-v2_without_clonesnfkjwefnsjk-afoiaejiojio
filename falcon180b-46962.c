//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define BOARD_SIZE (SIZE*SIZE)

int board[BOARD_SIZE];
int solution[BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = 0;
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

void print_solution() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", solution[i]);
    }
    printf("\n");
}

int is_valid(int value, int row, int col) {
    int start_row = (row / SIZE) * SIZE;
    int start_col = (col / SIZE) * SIZE;
    for (int i = start_row; i < start_row + SIZE; i++) {
        for (int j = start_col; j < start_col + SIZE; j++) {
            if (board[i * BOARD_SIZE + j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

int solve_sudoku() {
    srand(time(NULL));
    int row, col;
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row * BOARD_SIZE + col] == 0) {
                int value = rand() % 9 + 1;
                while (!is_valid(value, row, col)) {
                    value = (value + 1) % 9;
                }
                board[row * BOARD_SIZE + col] = value;
            }
        }
    }
    return 1;
}

int main() {
    init_board();
    solve_sudoku();
    print_board();
    return 0;
}