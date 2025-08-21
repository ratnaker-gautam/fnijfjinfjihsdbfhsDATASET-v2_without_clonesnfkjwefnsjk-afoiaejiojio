//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef struct {
    int x, y;
} Position;

Position board[SIZE][SIZE];

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("(%d,%d) ", board[i][j].x, board[i][j].y);
        }
        printf("\n");
    }
}

void movePiece(Position from, Position to) {
    board[to.x][to.y] = board[from.x][from.y];
    board[from.x][from.y] = (Position){0, 0};
}

int isValidMove(Position from, Position to) {
    if (from.x == to.x && from.y == to.y)
        return 0;

    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if (dx == 0 && dy == 0)
        return 0;

    if (dx == 1 && dy == 0)
        return 1;

    if (dx == -1 && dy == 0)
        return 1;

    if (dx == 0 && dy == 1)
        return 1;

    if (dx == 0 && dy == -1)
        return 1;

    return 0;
}

int main() {
    srand(time(NULL));
    initBoard();

    int player = 1;
    while (1) {
        printBoard();
        printf("Player %d's turn\n", player);

        int fromX, fromY, toX, toY;
        scanf("%d%d%d%d", &fromX, &fromY, &toX, &toY);

        if (isValidMove(board[fromX][fromY], board[toX][toY])) {
            movePiece(board[fromX][fromY], board[toX][toY]);
            player++;
        } else {
            printf("Invalid move\n");
        }

        if (player > 2) {
            printf("Draw\n");
            break;
        }
    }

    return 0;
}