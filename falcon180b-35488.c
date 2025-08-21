//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define MATCH 1
#define MISS 0

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void placeCard(char board[ROWS][COLS], int row, int col) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == row && j == col) {
                board[i][j] = '*';
            }
        }
    }
}

int checkMatch(char board[ROWS][COLS], int row, int col) {
    if (board[row][col] == '*') {
        return MATCH;
    } else if (board[row][col] == '-') {
        return MISS;
    } else {
        return -1;
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    int numCards = 0;
    int matches = 0;
    int misses = 0;

    while (numCards < ROWS * COLS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col] == '-') {
            placeCard(board, row, col);
            numCards++;
        }
    }

    int playerRow, playerCol;
    while (matches < ROWS * COLS) {
        printf("Enter your row and column: ");
        scanf("%d%d", &playerRow, &playerCol);
        int result = checkMatch(board, playerRow, playerCol);
        if (result == MATCH) {
            matches++;
        } else if (result == MISS) {
            misses++;
        }
    }

    printf("You have %d matches and %d misses.\n", matches, misses);

    return 0;
}