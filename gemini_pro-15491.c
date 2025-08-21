//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 35
#define HEIGHT 40

#define ALIVE 'X'
#define DEAD ' '

// The game board
char board[WIDTH][HEIGHT];

// The number of alive neighbors for each cell
int neighbors[WIDTH][HEIGHT];

// The next generation of the board
char nextBoard[WIDTH][HEIGHT];

// Initialize the game board
void initializeBoard() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Count the number of alive neighbors for each cell
void countNeighbors() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            neighbors[i][j] = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    int x = (i + dx + WIDTH) % WIDTH;
                    int y = (j + dy + HEIGHT) % HEIGHT;
                    if (board[x][y] == ALIVE) {
                        neighbors[i][j]++;
                    }
                }
            }
        }
    }
}

// Update the game board to the next generation
void updateBoard() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            nextBoard[i][j] = DEAD;
            if (board[i][j] == ALIVE) {
                if (neighbors[i][j] == 2 || neighbors[i][j] == 3) {
                    nextBoard[i][j] = ALIVE;
                }
            } else {
                if (neighbors[i][j] == 3) {
                    nextBoard[i][j] = ALIVE;
                }
            }
        }
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

// Print the game board
void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[j][i]);
        }
        printf("\n");
    }
}

int main() {
    initializeBoard();
    
    // Add some random alive cells
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (rand() % 10 == 0) {
                board[i][j] = ALIVE;
            }
        }
    }
    
    // Run the game loop
    while (true) {
        countNeighbors();
        updateBoard();
        printBoard();
        printf("\n");
        sleep(1);
    }
    
    return 0;
}