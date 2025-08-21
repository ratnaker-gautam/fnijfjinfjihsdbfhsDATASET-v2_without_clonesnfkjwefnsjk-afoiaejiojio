//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(char board[ROWS][COLS], int *x, int *y) {
    char ch;
    printf("Enter direction (w/a/s/d): ");
    scanf("%c", &ch);
    switch (ch) {
        case 'w':
            (*y)--;
            break;
        case 'a':
            (*x)--;
            break;
        case's':
            (*y)++;
            break;
        case 'd':
            (*x)++;
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

int main() {
    srand(time(0));
    char board[ROWS][COLS];
    initBoard(board);
    int x = 0, y = 0;
    int score = 0;
    int gameOver = 0;

    while (!gameOver) {
        printBoard(board);
        movePlayer(board, &x, &y);

        if (board[y][x] == '*') {
            score++;
            board[y][x] = '.';
        } else if (board[y][x] == '#') {
            gameOver = 1;
        }
    }

    printf("Game over. Your score is %d.\n", score);
    return 0;
}