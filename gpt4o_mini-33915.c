//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for white, 2 for black
} ChessGame;

void initializeBoard(ChessGame *game) {
    // Initialize empty board
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            game->board[i][j] = 0;

    // Place pieces for white
    game->board[0][0] = game->board[0][7] = 3;  // Rooks
    game->board[0][1] = game->board[0][6] = 4;  // Knights
    game->board[0][2] = game->board[0][5] = 5;  // Bishops
    game->board[0][3] = 6;                        // Queen
    game->board[0][4] = 7;                        // King
    for (int j = 0; j < BOARD_SIZE; j++)
        game->board[1][j] = 1;                   // Pawns

    // Place pieces for black
    game->board[7][0] = game->board[7][7] = 3;  // Rooks
    game->board[7][1] = game->board[7][6] = 4;  // Knights
    game->board[7][2] = game->board[7][5] = 5;  // Bishops
    game->board[7][3] = 6;                        // Queen
    game->board[7][4] = 7;                        // King
    for (int j = 0; j < BOARD_SIZE; j++)
        game->board[6][j] = 1;                   // Pawns

    game->turn = WHITE; // White starts first
}

void printBoard(ChessGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case 0: printf(". "); break; // Empty
                case 1: printf("P "); break; // Pawn
                case 3: printf("R "); break; // Rook
                case 4: printf("N "); break; // Knight
                case 5: printf("B "); break; // Bishop
                case 6: printf("Q "); break; // Queen
                case 7: printf("K "); break; // King
            }
        }
        printf("\n");
    }
    printf("Turn: %s\n", game->turn == WHITE ? "White" : "Black");
}

bool isMoveValid(ChessGame *game, int fromX, int fromY, int toX, int toY) {
    // Basic bounds checking
    if (toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return false;
    }

    // Check if the move is to an empty space or capture the opponent's piece
    if (game->board[toX][toY] == 0 || 
        (game->turn == WHITE && game->board[toX][toY] > 1) || 
        (game->turn == BLACK && game->board[toX][toY] <= 1)) {
        return true;
    }

    return false;
}

void makeMove(ChessGame *game, int fromX, int fromY, int toX, int toY) {
    if (isMoveValid(game, fromX, fromY, toX, toY)) {
        game->board[toX][toY] = game->board[fromX][fromY];
        game->board[fromX][fromY] = 0;
        game->turn = (game->turn == WHITE) ? BLACK : WHITE;  // Switch turn
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);

    while (true) {
        int fromX, fromY, toX, toY;
        printf("Enter your move (fromX fromY toX toY): ");
        scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);
        
        makeMove(&game, fromX, fromY, toX, toY);
        printBoard(&game);
    }

    return 0;
}