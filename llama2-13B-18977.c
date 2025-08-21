//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define ROWS 10
#define COLS 10
#define SQUARE_SIZE 50

// Structure to represent a cell in the game board
typedef struct {
    char symbol; // Symbol (X or O) stored in the cell
    int row; // Row number of the cell
    int col; // Column number of the cell
} Cell;

// Function to print the game board
void print_board(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j].symbol);
            if (board[i][j].symbol == 'X') {
                printf(" (X)");
            } else {
                printf(" (O)");
            }
            printf(" %d, %d\n", board[i][j].row, board[i][j].col);
        }
    }
}

// Function to get a random row and column for the game board
int get_random_row_col(Cell board[ROWS][COLS]) {
    int row = rand() % ROWS;
    int col = rand() % COLS;

    while (board[row][col].symbol != ' ' && board[row][col].symbol != '\0') {
        row = rand() % ROWS;
        col = rand() % COLS;
    }

    return row * COLS + col;
}

// Function to place an 'X' or 'O' in a random position on the game board
void place_symbol(Cell board[ROWS][COLS], char symbol) {
    int row = get_random_row_col(board);
    int col = get_random_row_col(board);

    board[row][col].symbol = symbol;

    printf("Place symbol %c at %d, %d\n", symbol, row, col);
}

// Function to check if a player has won
int check_win(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].symbol == 'X' && board[i][j + 1].symbol == 'X' && board[i][j + 2].symbol == 'X') {
                return 1; // Player X has won
            } else if (board[i][j].symbol == 'O' && board[i][j + 1].symbol == 'O' && board[i][j + 2].symbol == 'O') {
                return 2; // Player O has won
            }
        }
    }

    return 0; // No one has won
}

// Main game loop
int main() {
    Cell board[ROWS][COLS];
    int turn = 1; // Player X's turn

    // Initialize the game board with random symbols
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].symbol = ' ';
        }
    }

    // Place symbols in random positions until a player wins
    while (check_win(board) == 0) {
        place_symbol(board, turn % 2 == 0 ? 'X' : 'O');
        turn++;
    }

    // Print the final game board
    print_board(board);

    return 0;
}