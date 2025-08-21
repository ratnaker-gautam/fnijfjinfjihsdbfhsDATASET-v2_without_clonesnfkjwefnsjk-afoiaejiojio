//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define LIVE 'O'
#define DEAD '.'

// Function prototypes
void initializeBoard(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
void updateBoard(char current[ROWS][COLS], char next[ROWS][COLS]);
int countNeighbors(char board[ROWS][COLS], int row, int col);
void clearScreen();

// Main function
int main() {
    char board[ROWS][COLS];
    char nextBoard[ROWS][COLS];

    initializeBoard(board);
    
    while (1) {
        clearScreen();
        printBoard(board);
        updateBoard(board, nextBoard);

        // Copy nextBoard to board for the next iteration
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                board[r][c] = nextBoard[r][c];
            }
        }

        usleep(200000); // Delay for 200ms
    }

    return 0;
}

// Function to initialize the board with random live and dead cells
void initializeBoard(char board[ROWS][COLS]) {
    srand(time(0)); // Seed the random number generator
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = (rand() % 2) ? LIVE : DEAD;
        }
    }
}

// Function to print the board to the console
void printBoard(char board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            putchar(board[r][c]);
        }
        putchar('\n');
    }
}

// Function to update the board based on the Game of Life rules
void updateBoard(char current[ROWS][COLS], char next[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int neighbors = countNeighbors(current, r, c);
            if (current[r][c] == LIVE) {
                next[r][c] = (neighbors == 2 || neighbors == 3) ? LIVE : DEAD;
            } else {
                next[r][c] = (neighbors == 3) ? LIVE : DEAD;
            }
        }
    }
}

// Function to count the number of live neighbors around a given cell
int countNeighbors(char board[ROWS][COLS], int row, int col) {
    int count = 0;
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (r == row && c == col) continue; // Skip the cell itself
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == LIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to clear the console screen (Linux)
void clearScreen() {
    printf("\033[H\033[J");
}