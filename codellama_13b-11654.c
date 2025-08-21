//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
// Bingo Simulator in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Number of rows and columns in the bingo board
#define ROWS 5
#define COLS 5

// Structure to represent a bingo board
typedef struct {
    int rows[ROWS][COLS];
    int cols[COLS][ROWS];
    int diag1[ROWS];
    int diag2[ROWS];
} bingo_board;

// Function to print a bingo board
void print_board(bingo_board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board->rows[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo board is full
int is_full(bingo_board *board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->rows[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if a bingo board has a bingo
int has_bingo(bingo_board *board) {
    for (int i = 0; i < ROWS; i++) {
        if (board->rows[i][0] == 0) {
            return 0;
        }
        for (int j = 0; j < COLS; j++) {
            if (board->rows[i][j] == 0) {
                return 0;
            }
        }
    }
    for (int i = 0; i < COLS; i++) {
        if (board->cols[i][0] == 0) {
            return 0;
        }
        for (int j = 0; j < ROWS; j++) {
            if (board->cols[i][j] == 0) {
                return 0;
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        if (board->diag1[i] == 0) {
            return 0;
        }
    }
    for (int i = 0; i < ROWS; i++) {
        if (board->diag2[i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to play a bingo game
void play_bingo(bingo_board *board) {
    while (!is_full(board)) {
        int num = rand() % 25;
        int row = num / 5;
        int col = num % 5;
        board->rows[row][col] = 0;
        board->cols[col][row] = 0;
        board->diag1[row] = 0;
        board->diag2[row] = 0;
        print_board(board);
        if (has_bingo(board)) {
            printf("Bingo!\n");
            break;
        }
    }
}

int main() {
    bingo_board board;
    play_bingo(&board);
    return 0;
}