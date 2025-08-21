//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int x;
    int y;
    int player;
} Piece;

typedef struct {
    Piece pieces[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    int gameOver;
} Board;

Board createBoard() {
    Board board;
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        for (int j = 0; j < MAX_BOARD_SIZE; j++) {
            board.pieces[i][j].player = 0;
            board.pieces[i][j].x = j;
            board.pieces[i][j].y = i;
        }
    }
    board.gameOver = 0;
    return board;
}

void movePiece(Board *board, Point from, Point to, int player) {
    if (board->pieces[from.x][from.y].player!= player) {
        return;
    }
    board->pieces[from.x][from.y].player = 0;
    board->pieces[to.x][to.y].player = player;
}

int main() {
    Board board = createBoard();
    printf("Welcome to Checkers!n");

    while (!board.gameOver) {
        printf("Enter the move: from (x, y) to (x, y)\n");
        char *move = fgets(move, 100, stdin);
        char *token = strtok(move, " ");
        int from_x = atoi(token);
        token = strtok(NULL, " ");
        int from_y = atoi(token);
        token = strtok(NULL, " ");
        int to_x = atoi(token);
        token = strtok(NULL, " ");
        int to_y = atoi(token);

        Point from = {from_x, from_y};
        Point to = {to_x, to_y};
        int player = 1;

        if (from.x == to.x && from.y == to.y + 1) {
            movePiece(&board, from, to, player);
        } else if (from.x == to.x && from.y == to.y - 1) {
            movePiece(&board, from, to, player);
        } else if (from.x == to.x + 1 && from.y == to.y) {
            movePiece(&board, from, to, player);
        } else if (from.x == to.x - 1 && from.y == to.y) {
            movePiece(&board, from, to, player);
        } else if (from.x == to.x && (from.y == to.y + 2 || from.y == to.y - 2)) {
            movePiece(&board, from, to, player);
        } else if (from.x + 1 == to.x && from.y == to.y) {
            movePiece(&board, from, to, player);
        } else if (from.x - 1 == to.x && from.y == to.y) {
            movePiece(&board, from, to, player);
        } else if (from.x == to.x && (from.y + 2 == to.y || from.y - 2 == to.y)) {
            movePiece(&board, from, to, player);
        } else if (from.x + 1 == to.x && (from.y + 1 == to.y || from.y - 1 == to.y)) {
            movePiece(&board, from, to, player);
        } else if (from.x - 1 == to.x && (from.y + 1 == to.y || from.y - 1 == to.y)) {
            movePiece(&board, from, to, player);
        } else {
            printf("Invalid move!\n");
        }
    }

    if (board.gameOver) {
        printf("Game over! Player %d wins!\n", board.gameOver - 1);
    } else {
        printf("Game continues...\n");
    }

    return 0;
}