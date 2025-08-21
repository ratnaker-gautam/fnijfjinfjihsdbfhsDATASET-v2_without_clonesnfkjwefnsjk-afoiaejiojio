//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MIN_VALUE 0
#define MAX_VALUE 10

int board[ROWS][COLS];

void initializeBoard() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }
}

void printBoard() {
    int i, j;

    printf("--------\n");

    for (i = 0; i < ROWS; i++) {
        printf("|");

        for (j = 0; j < COLS; j++) {
            printf(" %2d |", board[i][j]);
        }

        printf("\n--------\n");
    }
}

int findMinimum(int minValue, int minIndexRow, int minIndexCol) {
    int i, j;
    int currentMin = board[minIndexRow][minIndexCol];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] < currentMin) {
                currentMin = board[i][j];
                minIndexRow = i;
                minIndexCol = j;
            }
        }
    }

    return currentMin;
}

void swap(int *row1, int *col1, int *row2, int *col2) {
    int tempRow1 = row1;
    int tempCol1 = col1;
    int tempRow2 = row2;
    int tempCol2 = col2;

    row1 = row2;
    col1 = col2;
    row2 = tempRow1;
    col2 = tempCol1;
}

void solve() {
    int minValue = MAX_VALUE;
    int minIndexRow, minIndexCol;
    int currentMin;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            currentMin = findMinimum(minValue, i, j);

            if (currentMin == board[i][j]) {
                swap(&board[i][j], &minValue, &board[minIndexRow], &minIndexCol);
                printBoard();
                printf("Swapped: (%d, %d) with (%d, %d)\n", i, j, minIndexRow, minIndexCol);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    printBoard();
    solve();

    return 0;
}