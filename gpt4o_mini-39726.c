//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 128

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Player currentPlayer;
} GameState;

void initializeGame(GameState *game) {
    memset(game->board, 0, sizeof(game->board));

    // Set up Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].type = PAWN;
        game->board[1][i].color = WHITE;
        game->board[6][i].type = PAWN;
        game->board[6][i].color = BLACK;
    }

    // Set up Rooks
    game->board[0][0].type = ROOK; game->board[0][0].color = WHITE;
    game->board[0][7].type = ROOK; game->board[0][7].color = WHITE;
    game->board[7][0].type = ROOK; game->board[7][0].color = BLACK;
    game->board[7][7].type = ROOK; game->board[7][7].color = BLACK;

    // Set up Knights
    game->board[0][1].type = KNIGHT; game->board[0][1].color = WHITE;
    game->board[0][6].type = KNIGHT; game->board[0][6].color = WHITE;
    game->board[7][1].type = KNIGHT; game->board[7][1].color = BLACK;
    game->board[7][6].type = KNIGHT; game->board[7][6].color = BLACK;

    // Set up Bishops
    game->board[0][2].type = BISHOP; game->board[0][2].color = WHITE;
    game->board[0][5].type = BISHOP; game->board[0][5].color = WHITE;
    game->board[7][2].type = BISHOP; game->board[7][2].color = BLACK;
    game->board[7][5].type = BISHOP; game->board[7][5].color = BLACK;

    // Set up Queens and Kings
    game->board[0][3].type = QUEEN; game->board[0][3].color = WHITE;
    game->board[0][4].type = KING; game->board[0][4].color = WHITE;
    game->board[7][3].type = QUEEN; game->board[7][3].color = BLACK;
    game->board[7][4].type = KING; game->board[7][4].color = BLACK;

    game->currentPlayer = WHITE;
}

void printBoard(GameState game) {
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece piece = game.board[row][col];
            char displayChar = '.';
            if (piece.type != EMPTY) {
                char *pieces = "PNBRQK";
                displayChar = (piece.color == WHITE) ? pieces[piece.type - 1] : pieces[piece.type - 1] + 32; // Lowercase for black
            }
            printf("%c ", displayChar);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool isMoveValid(GameState game, int srcRow, int srcCol, int destRow, int destCol) {
    // Basic checks: out of bounds, moving own piece
    if (srcRow < 0 || srcRow >= BOARD_SIZE || srcCol < 0 || srcCol >= BOARD_SIZE || 
        destRow < 0 || destRow >= BOARD_SIZE || destCol < 0 || destCol >= BOARD_SIZE) {
        return false;
    }
    Piece srcPiece = game.board[srcRow][srcCol];
    if (srcPiece.type == EMPTY || srcPiece.color != game.currentPlayer) {
        return false;
    }
    // Additional complex move validation logic can be implemented here...
    return true;
}

void makeMove(GameState *game, int srcRow, int srcCol, int destRow, int destCol) {
    if (isMoveValid(*game, srcRow, srcCol, destRow, destCol)) {
        game->board[destRow][destCol] = game->board[srcRow][srcCol];
        game->board[srcRow][srcCol].type = EMPTY;
        game->board[srcRow][srcCol].color = WHITE; // Reset state
        game->currentPlayer = (game->currentPlayer == WHITE) ? BLACK : WHITE;
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    GameState game;
    initializeGame(&game);
    
    while (true) {
        printBoard(game);
        printf("Enter move (e.g., e2 e4): ");
        char input[10];
        fgets(input, sizeof(input), stdin);
        
        int srcCol = input[0] - 'a';
        int srcRow = input[1] - '1';
        int destCol = input[3] - 'a';
        int destRow = input[4] - '1';

        makeMove(&game, srcRow, srcCol, destRow, destCol);
    }

    return 0;
}