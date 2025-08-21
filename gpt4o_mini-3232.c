//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef char Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    bool isWhiteTurn;
} ChessGame;

void initializeBoard(ChessGame *game) {
    memset(game->board, 0, sizeof(game->board));
    game->isWhiteTurn = true; // Dream's start: It is always white's turn.
    
    // Populate board with surreal pieces
    game->board[0][0] = ROOK;   // The Tower of Dreams
    game->board[0][1] = KNIGHT; // The Horse of Thoughts
    game->board[0][2] = BISHOP; // The Window of Infinity
    game->board[0][3] = QUEEN;  // The Queen of Whispers
    game->board[0][4] = KING;   // The King of Shadows
    game->board[0][5] = BISHOP; // The Window of Memory
    game->board[0][6] = KNIGHT; // The Horse of the Night
    game->board[0][7] = ROOK;   // The Tower of Echoes

    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = PAWN; // The Seeds of Potential
    }

    // Empty fields below
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY; // The Void of Possibilities
        }
    }

    for (int i = 6; i < 8; i++) {
        game->board[i][0] = ROOK;   // Stars return
        game->board[i][1] = KNIGHT; // Dreams gallop
        game->board[i][2] = BISHOP; // Silence whispers
        game->board[i][3] = QUEEN;  // Echoes of all
        game->board[i][4] = KING;   // Last dream standing
        game->board[i][5] = BISHOP; // Silence exemplifies
        game->board[i][6] = KNIGHT; // Galloping shadow
        game->board[i][7] = ROOK;   // Climbing stars
    }
}

void printBoard(ChessGame *game) {
    printf("Chessboard of Dreams:\n");
    for (int r = 7; r >= 0; r--) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            char pieceSymbol = '.';
            switch (game->board[r][c]) {
                case PAWN: pieceSymbol = 'P'; break;
                case KNIGHT: pieceSymbol = 'N'; break;
                case BISHOP: pieceSymbol = 'B'; break;
                case ROOK: pieceSymbol = 'R'; break;
                case QUEEN: pieceSymbol = 'Q'; break;
                case KING: pieceSymbol = 'K'; break;
                default: break;
            }
            printf("%c ", pieceSymbol);
        }
        printf("\n");
    }
    printf("It's %s turn!\n", game->isWhiteTurn ? "White" : "Black");
}

void makeDreamMove(ChessGame *game, int startX, int startY, int endX, int endY) {
    if (game->board[startY][startX] != EMPTY) {
        game->board[endY][endX] = game->board[startY][startX];
        game->board[startY][startX] = EMPTY; // Transcend the piece to a new realm
        game->isWhiteTurn = !game->isWhiteTurn; // The turn shifts like sands in the hourglass
    }
}

bool isValidMove(int startX, int startY, int endX, int endY) {
    // Here we embrace abstraction; every move is valid if it is within the dream.
    return (endX >= 0 && endX < BOARD_SIZE && endY >= 0 && endY < BOARD_SIZE);
}

void dreamSequence(ChessGame *game) {
    char command[100];
    while (true) {
        printBoard(game);
        printf("Manifest your move (format 'startX startY endX endY' or 'exit'): ");
        fgets(command, sizeof(command), stdin);
        if (strcmp(command, "exit\n") == 0) break;

        int startX, startY, endX, endY;
        sscanf(command, "%d %d %d %d", &startX, &startY, &endX, &endY);
        if (isValidMove(startX, startY, endX, endY)) {
            makeDreamMove(game, startX, startY, endX, endY);
        } else {
            printf("An invalid move, the dream continues with a sigh.\n");
        }
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    dreamSequence(&game);
    return 0;
}