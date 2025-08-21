//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WP, WN, WB, WR, WQ, WK, BP, BN, BB, BR, BQ, BK } Piece;

const char *pieceToString[] = {
    ". ", "P ", "N ", "B ", "R ", "Q ", "K ",
    "p ", "n ", "b ", "r ", "q ", "k "
};

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for white, 1 for black
} GameState;

void initBoard(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    game->turn = 0;

    game->board[0][0] = WR;
    game->board[0][1] = WN;
    game->board[0][2] = WB;
    game->board[0][3] = WQ;
    game->board[0][4] = WK;
    game->board[0][5] = WB;
    game->board[0][6] = WN;
    game->board[0][7] = WR;
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WP;
    }

    game->board[7][0] = BR;
    game->board[7][1] = BN;
    game->board[7][2] = BB;
    game->board[7][3] = BQ;
    game->board[7][4] = BK;
    game->board[7][5] = BB;
    game->board[7][6] = BN;
    game->board[7][7] = BR;
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[6][i] = BP;
    }
}

void printBoard(const GameState *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%s", pieceToString[game->board[i][j]]);
        }
        printf("\n");
    }
    printf("\n");
}

int isInBounds(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

int makeMove(GameState *game, const char *move) {
    int fromX = move[1] - '1';
    int fromY = move[0] - 'a';
    int toX = move[4] - '1';
    int toY = move[3] - 'a';

    if (!isInBounds(fromX, fromY) || !isInBounds(toX, toY)) {
        return 0; // Invalid move
    }

    Piece movingPiece = game->board[fromX][fromY];
    if ((game->turn == 0 && movingPiece < WK) || (game->turn == 1 && movingPiece > WK)) {
        return 0; // Not this player's turn
    }

    // Move the piece
    game->board[toX][toY] = movingPiece;
    game->board[fromX][fromY] = EMPTY;
    game->turn ^= 1; // switch turn
    return 1; // Move was successful
}

int main() {
    GameState game;
    initBoard(&game);
    char move[6];

    printBoard(&game);
    while (1) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        if (makeMove(&game, move)) {
            printBoard(&game);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}