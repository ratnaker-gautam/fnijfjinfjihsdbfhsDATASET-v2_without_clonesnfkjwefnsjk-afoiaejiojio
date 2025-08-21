//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define BOARD_SIZE 9

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    bool solved;
} SudokuBoard;

void print_board(SudokuBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(SudokuBoard *board, int row, int col, int value) {
    // Check row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[row][i] == value) {
            return false;
        }
    }

    // Check column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[i][col] == value) {
            return false;
        }
    }

    // Check 3x3 square
    int start_row = row - (row % 3);
    int start_col = col - (col % 3);
    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (board->board[i][j] == value) {
                return false;
            }
        }
    }

    return true;
}

void *solve_sudoku(void *arg) {
    SudokuBoard *board = (SudokuBoard *)arg;

    pthread_mutex_lock(&board->mutex);

    // Find an empty cell
    int row = -1;
    int col = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
        if (row != -1) {
            break;
        }
    }

    if (row == -1) {
        // No empty cells found, the board is solved
        board->solved = true;
        pthread_cond_signal(&board->cond);
        pthread_mutex_unlock(&board->mutex);
        return NULL;
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= BOARD_SIZE; value++) {
        if (is_valid_move(board, row, col, value)) {
            // The value is valid, so set it and recursively solve the board
            board->board[row][col] = value;
            solve_sudoku(board);
            if (board->solved) {
                // The board was solved, so unlock the mutex and return
                pthread_mutex_unlock(&board->mutex);
                return NULL;
            } else {
                // The board was not solved, so reset the value and try the next one
                board->board[row][col] = 0;
            }
        }
    }

    // No valid moves were found, so unlock the mutex and return
    pthread_mutex_unlock(&board->mutex);
    return NULL;
}

int main() {
    // Create a Sudoku board
    SudokuBoard board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j] = 0;
        }
    }

    // Initialize the mutex and condition variable
    pthread_mutex_init(&board.mutex, NULL);
    pthread_cond_init(&board.cond, NULL);

    // Create a thread to solve the board
    pthread_t thread;
    pthread_create(&thread, NULL, solve_sudoku, &board);

    // Wait for the board to be solved
    pthread_mutex_lock(&board.mutex);
    while (!board.solved) {
        pthread_cond_wait(&board.cond, &board.mutex);
    }
    pthread_mutex_unlock(&board.mutex);

    // Print the solved board
    print_board(&board);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&board.mutex);
    pthread_cond_destroy(&board.cond);

    return 0;
}