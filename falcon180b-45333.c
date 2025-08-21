//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOURS 8

typedef struct {
    int row;
    int col;
} Cell;

Cell board[ROWS][COLS];

int countNeighbours(Cell cell) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            Cell neighbour = {cell.row + i, cell.col + j};
            if (neighbour.row >= 0 && neighbour.row < ROWS && neighbour.col >= 0 && neighbour.col < COLS &&
                board[neighbour.row][neighbour.col].row == 1) {
                count++;
            }
        }
    }
    return count;
}

void generateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].row = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j].row == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateBoard();
    while (1) {
        system("clear");
        printBoard();
        printf("Press any key to continue...\n");
        getchar();
    }
    return 0;
}