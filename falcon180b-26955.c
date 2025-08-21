//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8

// Function to initialize the board
void initializeBoard(int board[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to display the board
void displayBoard(int board[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(board[i][j] == 1) {
                printf("*");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the neighbors of a cell
int countNeighbors(int board[ROWS][COLS], int x, int y) {
    int neighbors = 0;
    int i, j;
    for(i=-1; i<=1; i++) {
        for(j=-1; j<=1; j++) {
            if((i!= 0 || j!= 0) && (x+i >= 0 && x+i < COLS) && (y+j >= 0 && y+j < ROWS)) {
                if(board[y+j][x+i] == 1) {
                    neighbors++;
                }
            }
        }
    }
    return neighbors;
}

// Function to update the board
void updateBoard(int board[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if(neighbors == 2 || neighbors == 3) {
                board[i][j] = 1;
            }
            else if(neighbors < 2) {
                board[i][j] = 0;
            }
            else if(neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

// Function to run the game
void gameOfLife(int board[ROWS][COLS]) {
    int i;
    for(i=0; i<100; i++) {
        displayBoard(board);
        updateBoard(board);
    }
}

int main() {
    int board[ROWS][COLS];
    initializeBoard(board);
    gameOfLife(board);
    return 0;
}