//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

#define DEAD 0
#define ALIVE 1

// Function to initialize the board
void initializeBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Function to print the board
void printBoard(int board[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("■ ");
            } else {
                printf("□ ");
            }
        }
        printf("\n");
    }
}

// Function to count alive neighbors
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i;
            int nj = y + j;
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                count += board[ni][nj];
            }
        }
    }
    return count;
}

// Function to update the board
void updateBoard(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                newBoard[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                newBoard[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Copy newBoard to board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to randomize the board
void randomizeBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // Randomly set cell to ALIVE or DEAD
        }
    }
}

// Main function
int main() {
    int board[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator

    initializeBoard(board);
    randomizeBoard(board);

    while (1) {
        printBoard(board);
        updateBoard(board);
        usleep(200000); // Sleep for 200ms for a smoother animation
    }

    return 0;
}