//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The size of the game board
#define BOARD_SIZE 20

// Structure to represent a cell in the game board
typedef struct {
    int x;
    int y;
    int alive;
} Cell;

// Structure to represent the game board
typedef struct {
    Cell cells[BOARD_SIZE][BOARD_SIZE];
} Board;

// Function to initialize the game board
Board initBoard() {
    Board board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.cells[i][j].x = i;
            board.cells[i][j].y = j;
            board.cells[i][j].alive = 0;
        }
    }
    return board;
}

// Function to print the game board
void printBoard(Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", (board.cells[i][j].alive == 1)? '#' : '.');
        }
        printf("\n");
    }
}

// Function to update the state of a cell in the game board
void updateCell(Board *board, int x, int y) {
    // Check if the cell is alive
    if (board->cells[x][y].alive == 1) {
        // Check the neighboring cells
        int neighbors = 0;
        if (x > 0 && y > 0) {
            neighbors += board->cells[x - 1][y - 1].alive;
        }
        if (x > 0 && y < BOARD_SIZE - 1) {
            neighbors += board->cells[x - 1][y + 1].alive;
        }
        if (x < BOARD_SIZE - 1 && y > 0) {
            neighbors += board->cells[x + 1][y - 1].alive;
        }
        if (x < BOARD_SIZE - 1 && y < BOARD_SIZE - 1) {
            neighbors += board->cells[x + 1][y + 1].alive;
        }

        // Check if the cell should be alive
        if (neighbors == 2 || neighbors == 3) {
            board->cells[x][y].alive = 1;
        } else {
            board->cells[x][y].alive = 0;
        }
    }
}

// Function to update the state of the game board
void updateBoard(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            updateCell(board, i, j);
        }
    }
}

// Main function
int main() {
    Board board = initBoard();

    // Print the initial state of the board
    printBoard(board);

    // Update the state of the board for 20 generations
    for (int i = 0; i < 20; i++) {
        updateBoard(&board);

        // Print the updated state of the board
        printf("\nGeneration %d:\n", i + 1);
        printBoard(board);
    }

    return 0;
}