//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: surprised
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

void print_board() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            printf("%c", board[x][y].type);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            board[x][y].type = ' ';
            board[x][y].color = ' ';
            board[x][y].position.x = x;
            board[x][y].position.y = y;
        }
    }

    // Place the pieces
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

    // Print the board
    print_board();

    return 0;
}