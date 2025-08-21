//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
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

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    int matches = 0;

    while (matches < ROWS * COLS) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (board[row][col]!= '-');

        board[row][col] = '*';
        matches++;

        if (matches % 2 == 0) {
            int x, y;
            do {
                x = rand() % ROWS;
                y = rand() % COLS;
            } while (board[x][y]!= '-');

            board[x][y] = '*';
            matches++;
        }

        printBoard(board);
        printf("Matches found: %d\n", matches);
        printf("Press enter to continue...\n");
        getchar();
    }

    printf("Congratulations! You have found all the matches!\n");
    return 0;
}