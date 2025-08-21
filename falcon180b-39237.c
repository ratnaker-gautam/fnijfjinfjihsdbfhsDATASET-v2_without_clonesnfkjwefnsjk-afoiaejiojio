//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeCard(char board[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        board[row][col] = '*';
    }
}

int checkMatch(char board[ROWS][COLS], int row1, int col1, int row2, int col2) {
    if (board[row1][col1] == board[row2][col2]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    int cardsPlaced = 0;
    int matchesFound = 0;

    while (cardsPlaced < ROWS * COLS) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col] == '-') {
            placeCard(board, row, col);
            cardsPlaced++;
        }
    }

    int row1, col1, row2, col2;
    printf("Press any key to start...\n");
    getchar();

    while (matchesFound < ROWS * COLS) {
        printf("Current board:\n");
        printBoard(board);
        printf("Number of matches found: %d\n", matchesFound);

        row1 = rand() % ROWS;
        col1 = rand() % COLS;

        while (row1 == row2 && col1 == col2) {
            row2 = rand() % ROWS;
            col2 = rand() % COLS;
        }

        if (checkMatch(board, row1, col1, row2, col2)) {
            printf("Match found at (%d,%d) and (%d,%d)!\n", row1, col1, row2, col2);
            matchesFound++;
        } else {
            printf("No match found.\n");
        }

        getchar();
    }

    printf("Congratulations! You found all the matches!\n");

    return 0;
}