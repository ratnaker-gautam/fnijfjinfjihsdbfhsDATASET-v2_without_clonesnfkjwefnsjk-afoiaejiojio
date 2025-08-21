//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_BLACK 1
#define PIECE_WHITE 0
#define EMPTY 0

// Structure to represent a checker board
typedef struct {
    int board[BOARD_ROWS][BOARD_COLS];
    int turn; // 0 for black, 1 for white
} checker_board;

// Function to print the board
void print_board(checker_board* board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->board[i][j] == PIECE_BLACK) {
                printf("B");
            } else if (board->board[i][j] == PIECE_WHITE) {
                printf("W");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to make a move
void make_move(checker_board* board, int row, int col) {
    // Check if the move is valid
    if (row < 0 || row >= BOARD_ROWS || col < 0 || col >= BOARD_COLS || board->board[row][col] != EMPTY) {
        return;
    }

    // Update the board and the turn
    board->board[row][col] = board->turn;
    board->turn = board->turn == PIECE_BLACK ? PIECE_WHITE : PIECE_BLACK;
}

// Function to check if the game is over
bool is_game_over(checker_board* board) {
    // Check if any row, column, or diagonal has no empty squares
    for (int i = 0; i < BOARD_ROWS; i++) {
        if (board->board[i][0] == EMPTY && board->board[i][1] == EMPTY && board->board[i][2] == EMPTY) {
            return true;
        }
    }

    for (int i = 0; i < BOARD_COLS; i++) {
        if (board->board[0][i] == EMPTY && board->board[1][i] == EMPTY && board->board[2][i] == EMPTY) {
            return true;
        }
    }

    for (int i = 0; i < BOARD_ROWS; i++) {
        if (board->board[i][0] == EMPTY && board->board[i][1] == EMPTY && board->board[i][2] != EMPTY) {
            return true;
        }
    }

    for (int i = 0; i < BOARD_COLS; i++) {
        if (board->board[0][i] == EMPTY && board->board[1][i] == EMPTY && board->board[2][i] != EMPTY) {
            return true;
        }
    }

    return false;
}

// Main game loop
int main() {
    srand(time(NULL));

    // Initialize the board
    checker_board board = { .board = { { EMPTY, EMPTY, EMPTY }, { EMPTY, EMPTY, EMPTY }, { EMPTY, EMPTY, EMPTY } }, .turn = PIECE_BLACK };

    // Print the initial board
    print_board(&board);

    // Play the game
    while (!is_game_over(&board)) {
        // Get the user's move
        int row, col;
        printf("Enter row and column (1-7): ");
        scanf("%d%d", &row, &col);

        // Make the move
        make_move(&board, row, col);

        // Print the updated board
        print_board(&board);
    }

    return 0;
}