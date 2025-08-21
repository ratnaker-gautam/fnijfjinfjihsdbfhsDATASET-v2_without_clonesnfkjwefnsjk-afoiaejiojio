//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void initBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeRandomCard(char board[SIZE][SIZE]) {
    int i, j;
    srand(time(0));
    i = rand() % SIZE;
    j = rand() % SIZE;
    while (board[i][j]!= '-') {
        i = rand() % SIZE;
        j = rand() % SIZE;
    }
    board[i][j] = '*';
}

int main() {
    char board[SIZE][SIZE];
    initBoard(board);
    placeRandomCard(board);
    int moves = 0;
    int matches = 0;
    while (matches < SIZE * SIZE - 1) {
        printBoard(board);
        int x, y;
        printf("Enter your move: ");
        scanf("%d %d", &x, &y);
        if (board[x][y] == '*') {
            board[x][y] = 'X';
            matches++;
        } else if (board[x][y] == 'X') {
            board[x][y] = '*';
        } else {
            board[x][y] = 'O';
        }
        moves++;
        if (matches == SIZE * SIZE - 1) {
            printf("Congratulations! You won in %d moves.\n", moves);
        }
    }
    return 0;
}