//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Defining the size of the game board
#define SIZE 20

//Defining the number of iterations
#define ITERATIONS 100

//Defining the initial state of the game board
int board[SIZE][SIZE] = { {0, 0, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, 0, 0} };

//Function to print the game board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

//Function to calculate the number of alive neighbors
int countNeighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == 1) {
                count++;
            }
        }
    }
    return count;
}

//Function to update the game board
void updateBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int aliveNeighbors = countNeighbors(board, i, j);
            if(aliveNeighbors == 3 && board[i][j] == 0) {
                board[i][j] = 1;
            } else if(aliveNeighbors < 2 && board[i][j] == 1) {
                board[i][j] = 0;
            } else if(aliveNeighbors == 2 || aliveNeighbors == 3 && board[i][j] == 1) {
                board[i][j] = 1;
            }
        }
    }
}

//Function to run the game for a specified number of iterations
void runGame(int board[SIZE][SIZE], int iterations) {
    int i;
    for(i = 0; i < iterations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE] = { {0, 0, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, 0, 0} };
    int iterations = ITERATIONS;
    runGame(board, iterations);
    return 0;
}