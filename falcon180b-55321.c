//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void generateCard(int card[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void printCard(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void checkWin(int card[ROWS][COLS], int row, int col) {
    int i = 0;
    while (i < ROWS) {
        if (card[row][col] == card[row][col + i]) {
            i++;
        } else {
            i = 0;
        }
        if (i == COLS - 1) {
            printf("Bingo!\n");
            exit(0);
        }
    }
    i = 0;
    while (i < COLS) {
        if (card[row][col] == card[row + i][col]) {
            i++;
        } else {
            i = 0;
        }
        if (i == ROWS - 1) {
            printf("Bingo!\n");
            exit(0);
        }
    }
}

int main() {
    int card[ROWS][COLS];
    int row, col;
    generateCard(card);
    printCard(card);
    while (1) {
        printf("Enter row and column to mark: ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            if (card[row][col]!= 0) {
                printf("Already marked!\n");
            } else {
                card[row][col] = 0;
                printCard(card);
                checkWin(card, row, col);
            }
        } else {
            printf("Invalid input!\n");
        }
    }
    return 0;
}