//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

// Structure to represent a cell in the game of life
typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

// Function to initialize the game board
void initBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
            board[i][j].age = 0;
            board[i][j].alive = rand() % 2;
        }
    }
}

// Function to print the game board
void printBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j].alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int countAliveNeighbors(Cell board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE].alive) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the game board
void updateBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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

// Function to run the game of life simulation
void gameOfLife(int iterations) {
    Cell board[SIZE][SIZE];
    initBoard(board);
    int i;
    for (i = 0; i < iterations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    srand(time(NULL));
    gameOfLife(100);
    return 0;
}