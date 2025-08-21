//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define SQUARE_SIZE 50

// Structure to represent a square on the game board
typedef struct {
    char symbol; // Symbol (X or O) in the square
    int row; // Row of the square
    int col; // Column of the square
} Square;

// Function to print the game board
void print_board(Square board[][ROWS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j].symbol);
        }
        printf("\n");
    }
}

// Function to make a move
void make_move(Square board[][ROWS], int row, int col) {
    Square square = board[row][col];
    square.symbol = (square.symbol == 'X') ? 'O' : 'X';
    board[row][col] = square;
}

// Function to determine the winner
int check_winner(Square board[][ROWS]) {
    int rows[ROWS];
    int cols[COLS];
    int i, j;

    // Check rows
    for (i = 0; i < ROWS; i++) {
        rows[i] = 0;
        for (j = 0; j < COLS; j++) {
            if (board[i][j].symbol == 'X') {
                rows[i]++;
            }
        }
        if (rows[i] == COLS) {
            return 1; // Row winner
        }
    }

    // Check columns
    for (i = 0; i < ROWS; i++) {
        cols[i] = 0;
        for (j = 0; j < COLS; j++) {
            if (board[i][j].symbol == 'X') {
                cols[i]++;
            }
        }
        if (cols[i] == ROWS) {
            return 2; // Column winner
        }
    }

    // Check diagonals
    for (i = 0; i < ROWS; i++) {
        if (board[i][i].symbol == 'X') {
            if (board[i + 1][i + 1].symbol == 'X') {
                return 3; // Diagonal winner
            }
        }
    }

    return 0; // No winner
}

int main() {
    Square board[ROWS][COLS];
    int row, col;

    // Initialize the board with random symbols
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            board[row][col].symbol = 'X';
        }
    }

    // Print the initial board
    print_board(board);

    // Game loop
    while (1) {
        // Ask the player for a move
        printf("Enter row (1-%d) and column (1-%d): ", ROWS, COLS);
        scanf("%d%d", &row, &col);

        // Make the move
        make_move(board, row, col);

        // Check for a winner
        if (check_winner(board) != 0) {
            break; // A winner has been found
        }

        // Print the updated board
        print_board(board);
    }

    return 0;
}