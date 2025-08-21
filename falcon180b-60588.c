//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
#define DROPS 1000

int board[SIZE][SIZE]; // The percolation board
int drops[DROPS]; // The drops

// Initialize the board
void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Initialize the drops
void initDrops() {
    for (int i = 0; i < DROPS; i++) {
        drops[i] = rand() % SIZE + 1; // Random position on the board
        drops[i] = drops[i] % SIZE + 1; // Make sure it's within the board
    }
}

// Check if a drop is valid
int isValid(int x, int y) {
    if (x < 1 || x > SIZE || y < 1 || y > SIZE) {
        return 0; // Out of bounds
    }
    if (board[x - 1][y] == 1 || board[x][y - 1] == 1) {
        return 0; // Blocked by a wall
    }
    return 1; // Valid drop
}

// Place a drop on the board
void placeDrop(int x, int y) {
    board[x - 1][y] = 1; // Mark the spot as wet
}

// Percolate the drops
void percolate() {
    for (int i = 0; i < DROPS; i++) {
        int x = drops[i];
        int y = drops[i] + 1;
        while (isValid(x, y)) { // Keep going until we reach the bottom or a wall
            placeDrop(x, y);
            x++;
            y++;
        }
    }
}

// Print the board
void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initBoard();
    initDrops();
    percolate();
    printBoard();
    return 0;
}