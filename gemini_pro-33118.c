//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: sophisticated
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
    int color;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Board;

void initBoard(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].type = ' ';
            board->board[i][j].color = 0;
            board->board[i][j].position.x = i;
            board->board[i][j].position.y = j;
        }
    }

    // White pieces
    board->board[0][0].type = 'R';
    board->board[0][0].color = 1;
    board->board[0][1].type = 'N';
    board->board[0][1].color = 1;
    board->board[0][2].type = 'B';
    board->board[0][2].color = 1;
    board->board[0][3].type = 'Q';
    board->board[0][3].color = 1;
    board->board[0][4].type = 'K';
    board->board[0][4].color = 1;
    board->board[0][5].type = 'B';
    board->board[0][5].color = 1;
    board->board[0][6].type = 'N';
    board->board[0][6].color = 1;
    board->board[0][7].type = 'R';
    board->board[0][7].color = 1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i].type = 'P';
        board->board[1][i].color = 1;
    }

    // Black pieces
    board->board[7][0].type = 'r';
    board->board[7][0].color = -1;
    board->board[7][1].type = 'n';
    board->board[7][1].color = -1;
    board->board[7][2].type = 'b';
    board->board[7][2].color = -1;
    board->board[7][3].type = 'q';
    board->board[7][3].color = -1;
    board->board[7][4].type = 'k';
    board->board[7][4].color = -1;
    board->board[7][5].type = 'b';
    board->board[7][5].color = -1;
    board->board[7][6].type = 'n';
    board->board[7][6].color = -1;
    board->board[7][7].type = 'r';
    board->board[7][7].color = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[6][i].type = 'p';
        board->board[6][i].color = -1;
    }

    board->turn = 1;
}

void printBoard(Board *board) {
    printf("   a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c", board->board[i][j].type);
        }
        printf(" |\n");
    }
    printf(" +----------------+\n");
}

int main() {
    Board board;
    initBoard(&board);

    printBoard(&board);

    return 0;
}