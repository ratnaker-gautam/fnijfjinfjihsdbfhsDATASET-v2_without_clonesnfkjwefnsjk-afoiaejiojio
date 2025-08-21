//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2

int board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == WHITE) {
                printf("W ");
            } else if (board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Place the white pieces on the board.
    for (int i = 0; i < BOARD_SIZE; i += 2) {
        for (int j = 0; j < BOARD_SIZE; j += 2) {
            board[i][j] = WHITE;
        }
    }

    // Place the black pieces on the board.
    for (int i = 1; i < BOARD_SIZE; i += 2) {
        for (int j = 1; j < BOARD_SIZE; j += 2) {
            board[i][j] = BLACK;
        }
    }

    // Print the board.
    print_board();

    return 0;
}