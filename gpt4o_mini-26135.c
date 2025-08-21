//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, WHITE_PAWN, WHITE_ROOK, WHITE_KNIGHT, WHITE_BISHOP, WHITE_QUEEN, WHITE_KING,
    BLACK_PAWN, BLACK_ROOK, BLACK_KNIGHT, BLACK_BISHOP, BLACK_QUEEN, BLACK_KING
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    bool whiteToMove;
} ChessGame;

void initializeBoard(ChessGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE_PAWN;
        game->board[6][i] = BLACK_PAWN;
    }
    // Place rooks
    game->board[0][0] = WHITE_ROOK; game->board[0][7] = WHITE_ROOK;
    game->board[7][0] = BLACK_ROOK; game->board[7][7] = BLACK_ROOK;

    // Place knights
    game->board[0][1] = WHITE_KNIGHT; game->board[0][6] = WHITE_KNIGHT;
    game->board[7][1] = BLACK_KNIGHT; game->board[7][6] = BLACK_KNIGHT;

    // Place bishops
    game->board[0][2] = WHITE_BISHOP; game->board[0][5] = WHITE_BISHOP;
    game->board[7][2] = BLACK_BISHOP; game->board[7][5] = BLACK_BISHOP;

    // Place queens and kings
    game->board[0][3] = WHITE_QUEEN; game->board[0][4] = WHITE_KING;
    game->board[7][3] = BLACK_QUEEN; game->board[7][4] = BLACK_KING;

    game->whiteToMove = true;
}

void printBoard(const ChessGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case WHITE_PAWN: printf("P "); break;
                case WHITE_ROOK: printf("R "); break;
                case WHITE_KNIGHT: printf("N "); break;
                case WHITE_BISHOP: printf("B "); break;
                case WHITE_QUEEN: printf("Q "); break;
                case WHITE_KING: printf("K "); break;
                case BLACK_PAWN: printf("p "); break;
                case BLACK_ROOK: printf("r "); break;
                case BLACK_KNIGHT: printf("n "); break;
                case BLACK_BISHOP: printf("b "); break;
                case BLACK_QUEEN: printf("q "); break;
                case BLACK_KING: printf("k "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(const ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    // Check bounds
    if (startRow < 0 || startRow >= BOARD_SIZE || startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return false;
    }

    // Check if the move makes sense (simple checks)
    Piece piece = game->board[startRow][startCol];
    if (piece == EMPTY) return false;
    if ((piece > WHITE_KING && game->whiteToMove) || (piece < BLACK_PAWN && !game->whiteToMove)) return false;

    return true; // In a real game, more checks would be needed
}

void makeMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    if (isValidMove(game, startRow, startCol, endRow, endCol)) {
        game->board[endRow][endCol] = game->board[startRow][startCol];
        game->board[startRow][startCol] = EMPTY; 
        game->whiteToMove = !game->whiteToMove; // Switch turns
    } else {
        printf("Invalid Move!\n");
    }
}

int main(void) {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);

    while (true) {
        int startRow, startCol, endRow, endCol;
        printf("Enter move (startRow startCol endRow endCol): ");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);
        makeMove(&game, startRow, startCol, endRow, endCol);
        printBoard(&game);
    }

    return 0;
}