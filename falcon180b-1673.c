//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the board
#define ALIVE 1 // value for a live cell
#define DEAD 0 // value for a dead cell
#define NUM_NEIGHBOURS 8 // number of neighbours to consider

// create a new board
void createBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = DEAD;
        }
    }
}

// print the board
void printBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// count the number of live neighbours for a given cell
int countNeighbours(int board[][SIZE], int x, int y) {
    int i, j, count = 0;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            count += board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE];
        }
    }
    return count;
}

// update the board
void updateBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbours = countNeighbours(board, i, j);
            if (board[i][j] == ALIVE) {
                if (neighbours < 2 || neighbours > 3) {
                    board[i][j] = DEAD;
                }
            } else {
                if (neighbours == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

// main function
int main() {
    int board[SIZE][SIZE];
    createBoard(board);
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        board[x][y] = ALIVE;
    }
    int iterations = 0;
    while (iterations < 100) {
        printBoard(board);
        updateBoard(board);
        iterations++;
    }
    return 0;
}