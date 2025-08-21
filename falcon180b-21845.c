//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void init_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void print_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init_board(board);
    int matches = 0;
    int turns = 0;
    while (matches < ROWS * COLS / 2) {
        int row, col;
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == '-') {
            board[row][col] = 'X';
            matches++;
        } else {
            board[row][col] = '-';
        }
        print_board(board);
        printf("You have %d matches and %d turns.\n", matches, turns++);
        if (matches == ROWS * COLS / 2) {
            printf("Congratulations! You won!\n");
            break;
        }
    }
    return 0;
}