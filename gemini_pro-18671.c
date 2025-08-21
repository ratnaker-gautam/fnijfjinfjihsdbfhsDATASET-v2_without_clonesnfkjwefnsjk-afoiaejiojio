//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: medieval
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

Piece board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = ' ';
            board[i][j].color = 0;
            board[i][j].position.x = i;
            board[i][j].position.y = j;
        }
    }

    // Place the white pieces
    board[0][0].type = 'R';
    board[0][1].type = 'N';
    board[0][2].type = 'B';
    board[0][3].type = 'Q';
    board[0][4].type = 'K';
    board[0][5].type = 'B';
    board[0][6].type = 'N';
    board[0][7].type = 'R';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = 'P';
    }

    // Place the black pieces
    board[7][0].type = 'r';
    board[7][1].type = 'n';
    board[7][2].type = 'b';
    board[7][3].type = 'q';
    board[7][4].type = 'k';
    board[7][5].type = 'b';
    board[7][6].type = 'n';
    board[7][7].type = 'r';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[6][i].type = 'p';
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    initialize_board();
    print_board();

    return 0;
}