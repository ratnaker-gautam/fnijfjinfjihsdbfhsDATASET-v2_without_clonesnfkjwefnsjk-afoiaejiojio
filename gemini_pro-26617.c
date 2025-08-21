//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    Piece board[8][8];
} Board;

void initializeBoard(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->board[i][j].type = ' ';
            board->board[i][j].color = ' ';
            board->board[i][j].position.x = i;
            board->board[i][j].position.y = j;
        }
    }

    // Place the white pieces
    board->board[0][0].type = 'R';
    board->board[0][0].color = 'W';
    board->board[0][1].type = 'N';
    board->board[0][1].color = 'W';
    board->board[0][2].type = 'B';
    board->board[0][2].color = 'W';
    board->board[0][3].type = 'Q';
    board->board[0][3].color = 'W';
    board->board[0][4].type = 'K';
    board->board[0][4].color = 'W';
    board->board[0][5].type = 'B';
    board->board[0][5].color = 'W';
    board->board[0][6].type = 'N';
    board->board[0][6].color = 'W';
    board->board[0][7].type = 'R';
    board->board[0][7].color = 'W';

    for (int i = 0; i < 8; i++) {
        board->board[1][i].type = 'P';
        board->board[1][i].color = 'W';
    }

    // Place the black pieces
    board->board[7][0].type = 'R';
    board->board[7][0].color = 'B';
    board->board[7][1].type = 'N';
    board->board[7][1].color = 'B';
    board->board[7][2].type = 'B';
    board->board[7][2].color = 'B';
    board->board[7][3].type = 'Q';
    board->board[7][3].color = 'B';
    board->board[7][4].type = 'K';
    board->board[7][4].color = 'B';
    board->board[7][5].type = 'B';
    board->board[7][5].color = 'B';
    board->board[7][6].type = 'N';
    board->board[7][6].color = 'B';
    board->board[7][7].type = 'R';
    board->board[7][7].color = 'B';

    for (int i = 0; i < 8; i++) {
        board->board[6][i].type = 'P';
        board->board[6][i].color = 'B';
    }
}

void printBoard(Board *board) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < 8; j++) {
            printf("%c ", board->board[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    Board board;
    initializeBoard(&board);
    printBoard(&board);
    return 0;
}