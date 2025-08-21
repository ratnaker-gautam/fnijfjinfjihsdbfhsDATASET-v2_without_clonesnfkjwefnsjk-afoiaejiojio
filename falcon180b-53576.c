//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBORS 8

// Define the game board
int board[HEIGHT][WIDTH];

// Function to initialize the game board
void initializeBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the game board
void printBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of neighbors
int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && board[ny][nx] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the game board
void updateBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Function to run the game
void runGame() {
    srand(time(NULL));
    initializeBoard();
    while (1) {
        printBoard();
        updateBoard();
        usleep(100000);
    }
}

// Main function
int main() {
    runGame();
    return 0;
}