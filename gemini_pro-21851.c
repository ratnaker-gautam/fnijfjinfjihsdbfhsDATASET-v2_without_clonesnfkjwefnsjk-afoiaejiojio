//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: immersive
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

Piece board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = ' ';
            board[i][j].color = ' ';
            board[i][j].position.x = i;
            board[i][j].position.y = j;
        }
    }

    board[0][0].type = 'r';
    board[0][0].color = 'w';
    board[0][1].type = 'n';
    board[0][1].color = 'w';
    board[0][2].type = 'b';
    board[0][2].color = 'w';
    board[0][3].type = 'q';
    board[0][3].color = 'w';
    board[0][4].type = 'k';
    board[0][4].color = 'w';
    board[0][5].type = 'b';
    board[0][5].color = 'w';
    board[0][6].type = 'n';
    board[0][6].color = 'w';
    board[0][7].type = 'r';
    board[0][7].color = 'w';

    board[1][0].type = 'p';
    board[1][0].color = 'w';
    board[1][1].type = 'p';
    board[1][1].color = 'w';
    board[1][2].type = 'p';
    board[1][2].color = 'w';
    board[1][3].type = 'p';
    board[1][3].color = 'w';
    board[1][4].type = 'p';
    board[1][4].color = 'w';
    board[1][5].type = 'p';
    board[1][5].color = 'w';
    board[1][6].type = 'p';
    board[1][6].color = 'w';
    board[1][7].type = 'p';
    board[1][7].color = 'w';

    board[7][0].type = 'r';
    board[7][0].color = 'b';
    board[7][1].type = 'n';
    board[7][1].color = 'b';
    board[7][2].type = 'b';
    board[7][2].color = 'b';
    board[7][3].type = 'q';
    board[7][3].color = 'b';
    board[7][4].type = 'k';
    board[7][4].color = 'b';
    board[7][5].type = 'b';
    board[7][5].color = 'b';
    board[7][6].type = 'n';
    board[7][6].color = 'b';
    board[7][7].type = 'r';
    board[7][7].color = 'b';

    board[6][0].type = 'p';
    board[6][0].color = 'b';
    board[6][1].type = 'p';
    board[6][1].color = 'b';
    board[6][2].type = 'p';
    board[6][2].color = 'b';
    board[6][3].type = 'p';
    board[6][3].color = 'b';
    board[6][4].type = 'p';
    board[6][4].color = 'b';
    board[6][5].type = 'p';
    board[6][5].color = 'b';
    board[6][6].type = 'p';
    board[6][6].color = 'b';
    board[6][7].type = 'p';
    board[6][7].color = 'b';
}

void printBoard() {
    printf("   a b c d e f g h\n");
    printf(" +-----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].type == ' ') {
                printf("  ");
            } else {
                printf("%c%c", board[i][j].color, board[i][j].type);
            }
        }
        printf("|\n");
    }
    printf(" +-----------------\n");
    printf("   a b c d e f g h\n");
}

int main() {
    initBoard();
    printBoard();

    return 0;
}