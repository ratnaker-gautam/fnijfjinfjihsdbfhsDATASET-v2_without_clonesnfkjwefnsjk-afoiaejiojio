//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for Player 1, 2 for Player 2
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3 && (i + j) % 2 != 0) {
                game->board[i][j] = PLAYER1;
            } else if (i > 4 && (i + j) % 2 != 0) {
                game->board[i][j] = PLAYER2;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->turn = 1; // Start with Player 1
}

void printBoard(const GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case PLAYER1: printf("O "); break;
                case PLAYER2: printf("X "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(const GameState *game, int startRow, int startCol, int endRow, int endCol) {
    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) return false;
    if (game->board[endRow][endCol] != EMPTY) return false;

    // Normal move
    if (game->turn == 1 && rowDiff == 1 && abs(colDiff) == 1 && game->board[startRow][startCol] == PLAYER1)
        return true; 
    if (game->turn == 2 && rowDiff == -1 && abs(colDiff) == 1 && game->board[startRow][startCol] == PLAYER2)
        return true;

    // Jump move
    if ((game->turn == 1 && rowDiff == 2 && (colDiff == 2 || colDiff == -2)) ||
        (game->turn == 2 && rowDiff == -2 && (colDiff == 2 || colDiff == -2))) {
        int midRow = (startRow + endRow) / 2;
        int midCol = (startCol + endCol) / 2;
        if ((game->turn == 1 && game->board[midRow][midCol] == PLAYER2) ||
            (game->turn == 2 && game->board[midRow][midCol] == PLAYER1)) {
            return true;
        }
    }
    return false;
}

void makeMove(GameState *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = EMPTY;

    // Handle capture
    if (abs(endRow - startRow) == 2) {
        int midRow = (startRow + endRow) / 2;
        int midCol = (startCol + endCol) / 2;
        game->board[midRow][midCol] = EMPTY; // Remove captured piece
    }
}

void switchTurn(GameState *game) {
    game->turn = (game->turn == 1) ? 2 : 1;
}

bool hasAvailableMoves(const GameState *game) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((game->turn == 1 && game->board[row][col] == PLAYER1) ||
                (game->turn == 2 && game->board[row][col] == PLAYER2)) {
                for (int r = -2; r <= 2; r++) {
                    for (int c = -2; c <= 2; c++) {
                        if (abs(r) == abs(c) && r != 0) {
                            if (isValidMove(game, row, col, row + r, col + c)) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    GameState game;
    initializeBoard(&game);
    while (true) {
        printBoard(&game);
        if (!hasAvailableMoves(&game)) {
            printf("Player %d has no available moves. Player %d wins!\n", game.turn, (game.turn % 2) + 1);
            break;
        }
        
        printf("Player %d's turn. Enter move (e.g., 'a3 b4'): ", game.turn);
        char startColChar, endColChar;
        int startRow, endRow;
        scanf(" %c%d %c%d", &startColChar, &startRow, &endColChar, &endRow);

        int startCol = startColChar - 'a';
        int endCol = endColChar - 'a';
        startRow = 8 - startRow; // Convert display to array index
        endRow = 8 - endRow;

        if (isValidMove(&game, startRow, startCol, endRow, endCol)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            switchTurn(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}