//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 8
#define COLS 8
#define PIECES 6
#define BOARD_SIZE (ROWS * COLS)

// Structure to represent a checker piece
struct piece {
    char color; // Red or Black
    int row; // Row of the piece
    int col; // Column of the piece
};

// Function to print the board
void print_board(struct piece board[BOARD_SIZE][ROWS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].color == 'R') {
                printf("R");
            } else if (board[i][j].color == 'B') {
                printf("B");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to make a move
void make_move(struct piece board[BOARD_SIZE][ROWS], int row, int col) {
    // Check if the move is valid
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS || board[row][col].color == '.' || board[row][col].color == board[row][col + 1].color) {
        printf("Invalid move\n");
        return;
    }

    // Swap the pieces
    struct piece temp = board[row][col];
    board[row][col] = board[row][col + 1];
    board[row][col + 1] = temp;

    // Update the print board function
    print_board(board);
}

// Function to get a move from the user
int get_move(struct piece board[BOARD_SIZE][ROWS]) {
    int row, col;
    char input;

    do {
        printf("Enter row and column (R/B): ");
        scanf("%c%d%d", &input, &row, &col);

        // Check if the input is valid
        if (input != 'R' && input != 'B') {
            printf("Invalid input\n");
            continue;
        }

        // Make the move
        make_move(board, row, col);

    } while (1);

    return 0;
}

// Main game loop
int main() {
    // Initialize the board
    struct piece board[BOARD_SIZE][ROWS];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < ROWS; j++) {
            board[i][j].color = '.' ;
        }
    }

    // Start the game
    print_board(board);

    // Game loop
    while (1) {
        get_move(board);
    }

    return 0;
}