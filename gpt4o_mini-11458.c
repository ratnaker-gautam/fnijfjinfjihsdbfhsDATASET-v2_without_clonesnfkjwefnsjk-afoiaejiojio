//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 100

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player player;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Player currentPlayer;
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            game->board[i][j].type = EMPTY;
            game->board[i][j].player = WHITE;
        }
    }

    // Setting up the pieces for both players
    // Pawns
    for (int j = 0; j < BOARD_SIZE; ++j) {
        game->board[1][j].type = PAWN;
        game->board[1][j].player = WHITE;
        game->board[6][j].type = PAWN;
        game->board[6][j].player = BLACK;
    }

    // Rooks
    game->board[0][0].type = ROOK; game->board[0][0].player = WHITE;
    game->board[0][7].type = ROOK; game->board[0][7].player = WHITE;
    game->board[7][0].type = ROOK; game->board[7][0].player = BLACK;
    game->board[7][7].type = ROOK; game->board[7][7].player = BLACK;

    // Knights
    game->board[0][1].type = KNIGHT; game->board[0][1].player = WHITE;
    game->board[0][6].type = KNIGHT; game->board[0][6].player = WHITE;
    game->board[7][1].type = KNIGHT; game->board[7][1].player = BLACK;
    game->board[7][6].type = KNIGHT; game->board[7][6].player = BLACK;

    // Bishops
    game->board[0][2].type = BISHOP; game->board[0][2].player = WHITE;
    game->board[0][5].type = BISHOP; game->board[0][5].player = WHITE;
    game->board[7][2].type = BISHOP; game->board[7][2].player = BLACK;
    game->board[7][5].type = BISHOP; game->board[7][5].player = BLACK;

    // Queens and Kings
    game->board[0][3].type = QUEEN; game->board[0][3].player = WHITE;
    game->board[0][4].type = KING; game->board[0][4].player = WHITE;
    game->board[7][3].type = QUEEN; game->board[7][3].player = BLACK;
    game->board[7][4].type = KING; game->board[7][4].player = BLACK;

    game->currentPlayer = WHITE; // Starting with White
}

void printBoard(GameState *game) {
    char pieceSymbols[] = { '.', 'P', 'R', 'N', 'B', 'Q', 'K' };
    
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            Piece piece = game->board[i][j];
            char symbol = pieceSymbols[piece.type];
            if (piece.player == BLACK) {
                symbol = tolower(symbol);
            }
            printf("%c ", symbol);
        }
        printf("\n");
    }
    printf("Current Player: %s\n", game->currentPlayer == WHITE ? "White" : "Black");
}

int isMoveValid(GameState *game, int startX, int startY, int endX, int endY) {
    // Simplified validation: Check if the movement would land on an empty space or a piece of the opposite color.
    Piece startPiece = game->board[startX][startY];
    Piece endPiece = game->board[endX][endY];

    if (startPiece.type == EMPTY) return 0; // No piece to move
    if (startPiece.player == endPiece.player) return 0; // Can't capture own piece
    
    // Further detailed movement validation can be added here
    return 1;
}

void movePiece(GameState *game, int startX, int startY, int endX, int endY) {
    if (isMoveValid(game, startX, startY, endX, endY)) {
        game->board[endX][endY] = game->board[startX][startY];
        game->board[startX][startY].type = EMPTY; // Clear the original position
        game->currentPlayer = (game->currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    GameState game;
    initializeBoard(&game);

    while (1) {
        printBoard(&game);
        
        int startX, startY, endX, endY;
        printf("Enter your move (startX startY endX endY): ");
        if (scanf("%d %d %d %d", &startX, &startY, &endX, &endY) != 4) {
            printf("Invalid input, exitting.\n");
            break;
        }
        movePiece(&game, startX, startY, endX, endY);
    }
    
    return 0;
}