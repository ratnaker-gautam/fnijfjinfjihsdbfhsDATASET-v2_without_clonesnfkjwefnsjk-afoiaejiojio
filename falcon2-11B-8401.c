//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 4
#define COLS 4
int board[ROWS][COLS];
int numCards;
void printBoard(int board[ROWS][COLS]);
int main() {
    srand(time(NULL));
    numCards = 16;
    for (int i = 0; i < numCards; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        board[row][col] = i + 1;
    }
    printf("Welcome to the Memory Game!\n");
    printBoard(board);
    int row, col;
    printf("Turn 1\n");
    for (int i = 0; i < numCards; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            board[row][col] = i + 1;
            printf("Turn 1: ");
            printBoard(board);
            printf("\n");
            break;
        }
    }
    for (int i = 0; i < numCards; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            board[row][col] = i + 1;
            printf("Turn 2: ");
            printBoard(board);
            printf("\n");
            break;
        }
    }
    for (int i = 0; i < numCards; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            board[row][col] = i + 1;
            printf("Turn 3: ");
            printBoard(board);
            printf("\n");
            break;
        }
    }
    printf("Congratulations, you won the game!\n");
    return 0;
}
void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}