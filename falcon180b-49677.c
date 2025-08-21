//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)
#define MAX_ITERATIONS 500
#define NEIGHBOURS 8

// Define the cell state
typedef enum {
    DEAD = 0,
    ALIVE = 1
} CellState;

// Define the cell structure
typedef struct {
    int x;
    int y;
    CellState state;
} Cell;

// Define the board structure
typedef struct {
    Cell cells[BOARD_SIZE];
} Board;

// Generate a random board
void generateBoard(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->cells[i].state = rand() % 2;
    }
}

// Print the board
void printBoard(Board *board) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (board->cells[y * WIDTH + x].state == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of alive neighbours
int countAliveNeighbours(Board *board, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board->cells[ny * WIDTH + nx].state;
            }
        }
    }
    return count;
}

// Calculate the next generation of the board
void nextGeneration(Board *board) {
    Board newBoard;
    generateBoard(&newBoard);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbours = countAliveNeighbours(board, x, y);

            if (board->cells[y * WIDTH + x].state == ALIVE) {
                // Any live cell with fewer than two live neighbours dies as if caused by underpopulation.
                if (aliveNeighbours < 2) {
                    newBoard.cells[y * WIDTH + x].state = DEAD;
                }
                // Any live cell with more than three live neighbours dies, as if by overpopulation.
                else if (aliveNeighbours > 3) {
                    newBoard.cells[y * WIDTH + x].state = DEAD;
                }
                // Any live cell with two or three live neighbours lives on to the next generation.
                else {
                    newBoard.cells[y * WIDTH + x].state = ALIVE;
                }
            } else {
                // Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.
                if (aliveNeighbours == 3) {
                    newBoard.cells[y * WIDTH + x].state = ALIVE;
                }
            }
        }
    }

    // Copy the new board to the old board
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->cells[i] = newBoard.cells[i];
    }
}

// Main function
int main() {
    srand(time(NULL));

    Board board;
    generateBoard(&board);

    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        printBoard(&board);
        iterations++;
        nextGeneration(&board);
    }

    return 0;
}