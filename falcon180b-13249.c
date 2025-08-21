//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include<stdio.h>
#include<stdlib.h>

#define ROWS 10
#define COLS 10

void initBoard(int board[ROWS][COLS]);
void printBoard(int board[ROWS][COLS]);
void countNeighbors(int board[ROWS][COLS], int row, int col);

int main() {
    int board[ROWS][COLS] = {{0}};
    int row, col;

    initBoard(board);

    while(1) {
        system("clear");
        printBoard(board);
        usleep(500000);
    }

    return 0;
}

void initBoard(int board[ROWS][COLS]) {
    int row, col;
    for(row=0; row<ROWS; row++) {
        for(col=0; col<COLS; col++) {
            board[row][col] = rand()%2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int row, col;
    for(row=0; row<ROWS; row++) {
        for(col=0; col<COLS; col++) {
            if(board[row][col] == 0)
                printf("  ");
            else
                printf("* ");
        }
        printf("\n");
    }
}

void countNeighbors(int board[ROWS][COLS], int row, int col) {
    int count = 0;
    int i, j;

    for(i=-1; i<=1; i++) {
        for(j=-1; j<=1; j++) {
            if((i == 0 && j == 0) || (i == -1 && j == -1) || (i == 1 && j == 1))
                continue;

            int newRow = row + i;
            int newCol = col + j;

            if(newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS) {
                if(board[newRow][newCol] == 1)
                    count++;
            }
        }
    }

    return count;
}