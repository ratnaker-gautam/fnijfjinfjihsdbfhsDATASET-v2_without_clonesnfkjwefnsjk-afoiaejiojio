//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char type;
    char color;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void printBoard(Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board.board[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    Board board;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].type = ' ';
            board.board[i][j].color = ' ';
            board.board[i][j].position.x = i;
            board.board[i][j].position.y = j;
        }
    }

    // Place the pieces on the board
    board.board[0][0].type = 'R';
    board.board[0][0].color = 'w';
    board.board[0][1].type = 'N';
    board.board[0][1].color = 'w';
    board.board[0][2].type = 'B';
    board.board[0][2].color = 'w';
    board.board[0][3].type = 'Q';
    board.board[0][3].color = 'w';
    board.board[0][4].type = 'K';
    board.board[0][4].color = 'w';
    board.board[0][5].type = 'B';
    board.board[0][5].color = 'w';
    board.board[0][6].type = 'N';
    board.board[0][6].color = 'w';
    board.board[0][7].type = 'R';
    board.board[0][7].color = 'w';

    board.board[7][0].type = 'r';
    board.board[7][0].color = 'b';
    board.board[7][1].type = 'n';
    board.board[7][1].color = 'b';
    board.board[7][2].type = 'b';
    board.board[7][2].color = 'b';
    board.board[7][3].type = 'q';
    board.board[7][3].color = 'b';
    board.board[7][4].type = 'k';
    board.board[7][4].color = 'b';
    board.board[7][5].type = 'b';
    board.board[7][5].color = 'b';
    board.board[7][6].type = 'n';
    board.board[7][6].color = 'b';
    board.board[7][7].type = 'r';
    board.board[7][7].color = 'b';

    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].type = 'P';
            board.board[i][j].color = 'w';
            board.board[7 - i][j].type = 'p';
            board.board[7 - i][j].color = 'b';
        }
    }

    // Print the board
    printBoard(board);

    return 0;
}