//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    bool isWhiteTurn;
} ChessGame;

void initializeBoard(ChessGame *game) {
    // Initialize an empty board
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            game->board[i][j] = EMPTY;
        }
    }

    // Place Pawns
    for (int j = 0; j < SIZE; ++j) {
        game->board[1][j] = PAWN;  // White pawns
        game->board[6][j] = PAWN;  // Black pawns
    }

    // Place Rooks
    game->board[0][0] = game->board[0][7] = ROOK; // White
    game->board[7][0] = game->board[7][7] = ROOK; // Black

    // Place Knights
    game->board[0][1] = game->board[0][6] = KNIGHT; // White
    game->board[7][1] = game->board[7][6] = KNIGHT; // Black

    // Place Bishops
    game->board[0][2] = game->board[0][5] = BISHOP; // White
    game->board[7][2] = game->board[7][5] = BISHOP; // Black

    // Place Queens
    game->board[0][3] = QUEEN; // White
    game->board[7][3] = QUEEN; // Black

    // Place Kings
    game->board[0][4] = KING; // White
    game->board[7][4] = KING; // Black

    game->isWhiteTurn = true;
}

void printBoard(ChessGame *game) {
    for (int i = SIZE - 1; i >= 0; --i) {
        for (int j = 0; j < SIZE; ++j) {
            switch (game->board[i][j]) {
                case EMPTY:   printf(". "); break;
                case PAWN:    printf("P "); break;
                case KNIGHT:  printf("N "); break;
                case BISHOP:  printf("B "); break;
                case ROOK:    printf("R "); break;
                case QUEEN:   printf("Q "); break;
                case KING:    printf("K "); break;
            }
        }
        printf("\n");
    }
    printf("Current turn: %s\n", game->isWhiteTurn ? "White" : "Black");
}

bool isLegalMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    // Implement basic legal move checking (this can be enhanced)
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return false;
    }

    Piece movingPiece = game->board[startRow][startCol];
    if (movingPiece == EMPTY || (game->isWhiteTurn && movingPiece > PAWN && movingPiece < KING) ||
        (!game->isWhiteTurn && movingPiece < PAWN)) {
        return false;
    }

    // Implement simple movement logic for pawns
    if (movingPiece == PAWN) {
        int direction = game->isWhiteTurn ? 1 : -1;
        return (startCol == endCol && (endRow - startRow) == direction);
    }

    // For this example, let's just allow simple moves for pawns.
    return true;
}

void makeMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    if (isLegalMove(game, startRow, startCol, endRow, endCol)) {
        game->board[endRow][endCol] = game->board[startRow][startCol]; // Move piece
        game->board[startRow][startCol] = EMPTY; // Empty the original position
        game->isWhiteTurn = !game->isWhiteTurn; // Switch turns
    } else {
        printf("Illegal move!\n");
    }
}

void shapeShiftingAI(ChessGame *game) {
    // Simple AI that decides on a pawns movement
    int direction = game->isWhiteTurn ? 1 : -1;
    for (int col = 0; col < SIZE; ++col) {
        for (int row = (game->isWhiteTurn ? 1 : 6); row < 3; row += direction) {
            if (game->board[row][col] == PAWN) {
                if (isLegalMove(game, row, col, row + direction, col)) {
                    makeMove(game, row, col, row + direction, col);
                    return;
                }
            }
        }
    }
    printf("AI could not find a legal move.\n");
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);

    while (true) {
        if (game.isWhiteTurn) {
            int startRow, startCol, endRow, endCol;
            printf("Enter your move (start_row start_col end_row end_col): ");
            scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);
            makeMove(&game, startRow, startCol, endRow, endCol);
        } else {
            printf("AI is thinking...\n");
            shapeShiftingAI(&game);
        }
        printBoard(&game);
    }

    return 0;
}