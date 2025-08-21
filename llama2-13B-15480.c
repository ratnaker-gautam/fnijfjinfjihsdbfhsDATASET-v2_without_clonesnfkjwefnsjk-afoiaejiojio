//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Structure to represent a cell in the game board
typedef struct {
    char symbol;  // Symbol on the cell ('.' or 'O')
    int row;      // Row number
    int col;     // Column number
} Cell;

// Function to print the game board
void print_board(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j].symbol);
        }
        printf("\n");
    }
}

// Function to get a random cell from the game board
Cell get_random_cell(Cell board[ROWS][COLS]) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    return board[row][col];
}

// Function to make a move on the game board
void make_move(Cell board[ROWS][COLS], Cell move) {
    board[move.row][move.col].symbol = move.symbol;
}

// Function to check if the game is over
int is_game_over(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].symbol == '.') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    // Initialize the game board
    Cell board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].symbol = '.';
        }
    }

    // Play the game
    for (int i = 0; i < 10; i++) {
        // Get a random cell from the game board
        Cell move = get_random_cell(board);

        // Make the move
        make_move(board, move);

        // Check if the game is over
        if (is_game_over(board)) {
            break;
        }
    }

    // Print the final game board
    print_board(board);

    return 0;
}