//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 10
#define COLS 10

// Structure to represent a cell in the table game
typedef struct {
    char symbol;  // Symbol (X or O)
    int row;      // Row position
    int col;     // Column position
} Cell;

// Function to print the table game board
void print_board(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j].symbol);
        }
        printf("\n");
    }
}

// Function to get a random cell to place the X or O symbol
Cell get_random_cell(Cell board[ROWS][COLS]) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    Cell cell;
    cell.symbol = (rand() % 2) ? 'X' : 'O';
    cell.row = row;
    cell.col = col;
    return cell;
}

// Function to place the X or O symbol in a random cell
void place_symbol(Cell board[ROWS][COLS]) {
    Cell cell = get_random_cell(board);
    board[cell.row][cell.col].symbol = cell.symbol;
}

// Function to check if the game is over
int is_game_over(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].symbol == ' ') {
                return 0;  // Not game over
            }
        }
        return 1;  // Game over
    }
    return 0;
}

// Function to print the winner
void print_winner(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].symbol == 'X') {
                printf("X wins! \n");
                return;
            } else if (board[i][j].symbol == 'O') {
                printf("O wins! \n");
                return;
            }
        }
    }
    printf("It's a draw! \n");
}

int main() {
    // Initialize the board
    Cell board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].symbol = ' ';
        }
    }

    // Play the game until it's over
    while (!is_game_over(board)) {
        place_symbol(board);
    }

    // Print the winner
    print_winner(board);

    return 0;
}