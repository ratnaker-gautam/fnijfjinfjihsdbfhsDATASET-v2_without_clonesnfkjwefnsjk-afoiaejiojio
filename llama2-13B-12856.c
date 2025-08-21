//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define SQUARE_SIZE 50

// Define a struct to represent a game board square
typedef struct {
    char symbol;   // Symbol (X or O)
    int row;      // Row index
    int col;      // Column index
} Square;

// Function to print the game board
void print_board(Square board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j].symbol);
            if (board[i][j].symbol == 'X') {
                printf(" %d", board[i][j].row * COLS + board[i][j].col);
            }
            printf(" ");
        }
        printf("\n");
    }
}

// Function to get a random row and column index
int get_random_index(Square board[ROWS][COLS]) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    while (board[row][col].symbol != 0) {
        row = rand() % ROWS;
        col = rand() % COLS;
    }
    return row * COLS + col;
}

// Function to place an X or O on the game board
void place_symbol(Square board[ROWS][COLS], char symbol) {
    int row = get_random_index(board);
    int col = get_random_index(board);
    board[row][col].symbol = symbol;
    printf("%c placed at (%d, %d)\n", symbol, row, col);
}

// Function to check if the game is over
int check_game_over(Square board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].symbol == 0) {
                return 0; // Game not over
            }
        }
    }
    return 1; // Game over
}

int main() {
    // Initialize the game board
    Square board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].symbol = 0;
        }
    }

    // Play the game
    for (int i = 0; i < 10; i++) {
        // Place an X or O on the board
        char symbol = 'X';
        place_symbol(board, symbol);

        // Print the game board
        print_board(board);

        // Check if the game is over
        if (check_game_over(board)) {
            break;
        }
    }

    return 0;
}