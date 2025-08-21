//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cells in the game
#define MAX_ROWS 20
#define MAX_COLS 30

// Define the number of iterations to run the game
#define MAX_ITERATIONS 100

// Define the structure of a cell
typedef struct {
    int row;
    int col;
    int age;
    int alive;
} Cell;

// Initialize the game board with random cells
void initializeBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].age = 0;
            board[i][j].alive = rand() % 2;
        }
    }
}

// Print the current state of the game board
void printBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i][j].alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of alive neighbors of a cell
int countAliveNeighbors(Cell board[MAX_ROWS][MAX_COLS], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (row + i >= 0 && row + i < MAX_ROWS) && (col + j >= 0 && col + j < MAX_COLS)) {
                if (board[row + i][col + j].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Update the state of the game board
void updateBoard(Cell board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int aliveNeighbors = countAliveNeighbors(board, i, j);
            if (board[i][j].alive) {
                if (aliveNeighbors < 2 || aliveNeighbors > 3) {
                    board[i][j].alive = 0;
                }
            } else {
                if (aliveNeighbors == 3) {
                    board[i][j].alive = 1;
                }
            }
            board[i][j].age++;
        }
    }
}

// Run the game for a specified number of iterations
void runGame(Cell board[MAX_ROWS][MAX_COLS], int iterations) {
    for (int i = 0; i < iterations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    Cell board[MAX_ROWS][MAX_COLS];
    initializeBoard(board);
    runGame(board, MAX_ITERATIONS);
    return 0;
}