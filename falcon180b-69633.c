//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY '.'
#define BLACK 'B'
#define WHITE 'W'
#define FULL '*'

char board[SIZE][SIZE];

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isLegal(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    if (board[x][y]!= EMPTY) {
        return 0;
    }
    return 1;
}

int countPieces(char c) {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == c) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    initBoard();
    printBoard();
    int player = 1;
    while (1) {
        system("clear");
        printBoard();
        int x, y;
        if (player % 2 == 0) {
            printf("White's turn\n");
        } else {
            printf("Black's turn\n");
        }
        scanf("%d %d", &x, &y);
        if (!isLegal(x, y)) {
            printf("Invalid move\n");
            continue;
        }
        board[x][y] = (player % 2 == 0)? BLACK : WHITE;
        player++;
        if (countPieces(BLACK) == 0 || countPieces(WHITE) == 0) {
            printf("Game over!\n");
            break;
        }
    }
    return 0;
}