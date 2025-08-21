//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 50

void createBoard(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration(int board[ROW][COL]) {
    int newBoard[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int aliveNeighbours = 0;
            if (i > 0 && board[i-1][j] == 1) {
                aliveNeighbours++;
            }
            if (i < ROW - 1 && board[i+1][j] == 1) {
                aliveNeighbours++;
            }
            if (j > 0 && board[i][j-1] == 1) {
                aliveNeighbours++;
            }
            if (j < COL - 1 && board[i][j+1] == 1) {
                aliveNeighbours++;
            }
            if (aliveNeighbours == 3 || aliveNeighbours == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROW][COL];
    createBoard(board);
    printBoard(board);
    for (int i = 0; i < 5; i++) {
        nextGeneration(board);
        printBoard(board);
        usleep(100000);
    }
    return 0;
}