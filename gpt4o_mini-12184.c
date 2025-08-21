//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define GENERATIONS 100

char board[HEIGHT][WIDTH];
char nextBoard[HEIGHT][WIDTH];

void initializeBoard() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            board[y][x] = ' ';
        }
    }

    // Create a spaceship pattern (Glider)
    board[1][2] = '#';
    board[2][3] = '#';
    board[3][1] = '#';
    board[3][2] = '#';
    board[3][3] = '#';
}

void printBoard() {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(board[y][x]);
        }
        putchar('\n');
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + j + WIDTH) % WIDTH;
            int newY = (y + i + HEIGHT) % HEIGHT;
            if (board[newY][newX] == '#') {
                count++;
            }
        }
    }
    
    return count;
}

void updateBoard() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int neighbors = countNeighbors(x, y);
            if (board[y][x] == '#') {
                nextBoard[y][x] = (neighbors < 2 || neighbors > 3) ? ' ' : '#';
            } else {
                nextBoard[y][x] = (neighbors == 3) ? '#' : ' ';
            }
        }
    }

    // Copy the nextBoard to board
    memcpy(board, nextBoard, sizeof(board));
}

int main() {
    initializeBoard();
    printf("Welcome to Conway's Game of Life!\n");

    for (int gen = 0; gen < GENERATIONS; ++gen) {
        printBoard();
        updateBoard();
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    printf("Thank you for playing!\n");
    return 0;
}