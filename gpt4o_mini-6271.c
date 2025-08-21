//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE_PAWN 'P'
#define BLACK_PAWN 'p'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void init_board(ChessBoard *cb) {
    memset(cb->board, EMPTY, sizeof(cb->board));
    
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        cb->board[1][i] = WHITE_PAWN;  // White pawns on the second row
        cb->board[6][i] = BLACK_PAWN;  // Black pawns on the seventh row
    }
    // Place rooks, knights, bishops, queens, kings
    cb->board[0][0] = cb->board[0][7] = 'R';  // Rooks
    cb->board[0][1] = cb->board[0][6] = 'N';  // Knights
    cb->board[0][2] = cb->board[0][5] = 'B';  // Bishops
    cb->board[0][3] = 'Q';  // Queen
    cb->board[0][4] = 'K';  // King

    cb->board[7][0] = cb->board[7][7] = 'r';  // Rooks
    cb->board[7][1] = cb->board[7][6] = 'n';  // Knights
    cb->board[7][2] = cb->board[7][5] = 'b';  // Bishops
    cb->board[7][3] = 'q';  // Queen
    cb->board[7][4] = 'k';  // King
}

void print_board(const ChessBoard *cb) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(int startx, int starty, int endx, int endy) {
    if (startx < 0 || startx >= BOARD_SIZE || starty < 0 || starty >= BOARD_SIZE ||
        endx < 0 || endx >= BOARD_SIZE || endy < 0 || endy >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    return 1; // Valid move range
}

void move_piece(ChessBoard *cb, int startx, int starty, int endx, int endy) {
    if (is_valid_move(startx, starty, endx, endy)) {
        cb->board[endx][endy] = cb->board[startx][starty];
        cb->board[startx][starty] = EMPTY;
    } else {
        printf("Invalid Move!\n");
    }
}

int main() {
    ChessBoard cb;
    init_board(&cb);
    print_board(&cb);

    // Sample moves
    printf("Moving a pawn from (1, 0) to (3, 0)\n");
    move_piece(&cb, 1, 0, 3, 0);  // White moves the pawn
    print_board(&cb);

    printf("Moving a pawn from (6, 0) to (5, 0)\n");
    move_piece(&cb, 6, 0, 5, 0);  // Black moves the pawn
    print_board(&cb);

    printf("Attempting an invalid move from (3, 0) to (8, 0)\n");
    move_piece(&cb, 3, 0, 8, 0);  // Invalid move
    print_board(&cb);

    return 0;
}