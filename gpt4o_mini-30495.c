//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row + col) % 2 == 1) {
                if (row < 3) {
                    game->board[row][col] = 'B'; // Black pieces
                } else if (row > 4) {
                    game->board[row][col] = 'R'; // Red pieces
                } else {
                    game->board[row][col] = '.'; // Empty squares
                }
            } else {
                game->board[row][col] = ' '; // Unplayable squares
            }
        }
    }
    game->currentPlayer = 0; // 0 for Black, 1 for Red
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    char currentPiece = game->board[startRow][startCol];
    char targetPiece = game->board[endRow][endCol];

    if (targetPiece != '.') {
        return 0; // Target square must be empty
    }

    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;

    if (currentPiece == 'B' && rowDiff == 1 && (colDiff == 1 || colDiff == -1 && targetPiece == ' ')) {
        return 1; // Normal move for Black piece
    }

    if (currentPiece == 'R' && rowDiff == -1 && (colDiff == 1 || colDiff == -1 && targetPiece == ' ')) {
        return 1; // Normal move for Red piece
    }

    return 0; // Invalid move
}

void makeMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol]; // Move piece
    game->board[startRow][startCol] = '.'; // Empty starting square
}

void switchPlayer(Game *game) {
    game->currentPlayer = 1 - game->currentPlayer; // Switch between 0 and 1
}

void getMoveInput(Game *game, int *startRow, int *startCol, int *endRow, int *endCol) {
    char startPos[3], endPos[3];

    printf("Player %d's turn (enter move as 'A1 B2'): ", game->currentPlayer + 1);
    fgets(startPos, 3, stdin);
    fgets(endPos, 3, stdin);

    *startRow = startPos[1] - '1';
    *startCol = startPos[0] - 'A';
    *endRow = endPos[1] - '1';
    *endCol = endPos[0] - 'A';
}

int main() {
    Game game;
    initializeBoard(&game);
    printBoard(&game);
    int startRow, startCol, endRow, endCol;

    while (1) {
        getMoveInput(&game, &startRow, &startCol, &endRow, &endCol);

        if (isValidMove(&game, startRow, startCol, endRow, endCol)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            printBoard(&game);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}