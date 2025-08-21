//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define SIZE 50 // Size of the game board
#define NEIGHBORS 8 // Number of neighbors for each cell

// Function to print the game board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to initialize the game board
void initBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to count the number of neighbors for a given cell
int countNeighbors(int board[SIZE][SIZE], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                count += board[r][c];
            }
        }
    }
    return count;
}

// Function to update the game board
void updateBoard(int board[SIZE][SIZE]) {
    int newBoard[SIZE][SIZE];
    initBoard(newBoard);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = countNeighbors(board, i, j);
            if (board[i][j] == 1 && count < 2) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to run the game
void gameOfLife(int board[SIZE][SIZE]) {
    int generation = 0;
    while (1) {
        printf("Generation %d:\n", generation);
        printBoard(board);
        updateBoard(board);
        generation++;
        if (generation == 100) {
            break;
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    initBoard(board);
    int x, y;
    printf("Enter the coordinates of the cells to activate: ");
    scanf("%d %d", &x, &y);
    board[x][y] = 1;
    gameOfLife(board);
    return 0;
}