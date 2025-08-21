//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define RED 'R'
#define BLACK 'B'

typedef struct {
    char board[SIZE][SIZE];
    char turn; // Current player's turn
} Game;

void initializeBoard(Game *game) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) { // Checkers are on the black squares
                if (i < 3)
                    game->board[i][j] = BLACK; // Black pieces
                else if (i > 4)
                    game->board[i][j] = RED; // Red pieces
                else
                    game->board[i][j] = EMPTY; // Empty squares
            } else {
                game->board[i][j] = EMPTY; // White squares are empty
            }
        }
    }
    game->turn = RED; // Red goes first
}

void printBoard(const Game *game) {
    int i, j;
    printf("  A B C D E F G H\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE)
        return 0; // Move out of bounds
    if (game->board[toRow][toCol] != EMPTY)
        return 0; // Destination not empty

    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;
    if (abs(rowDiff) == 1 && abs(colDiff) == 1) {
        // Regular move
        return (game->board[fromRow][fromCol] == game->turn);
    } else if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
        // Capture move
        int capturedRow = fromRow + rowDiff / 2;
        int capturedCol = fromCol + colDiff / 2;
        if (game->board[capturedRow][capturedCol] != EMPTY &&
            game->board[capturedRow][capturedCol] != game->turn) {
            return 1; // Valid capture
        }
    }
    return 0; // Invalid move
}

void makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (abs(toRow - fromRow) == 2) { // Capture move
        int capturedRow = (fromRow + toRow) / 2;
        int capturedCol = (fromCol + toCol) / 2;
        game->board[capturedRow][capturedCol] = EMPTY; // Remove captured piece
    }
    game->board[toRow][toCol] = game->board[fromRow][fromCol]; // Move piece
    game->board[fromRow][fromCol] = EMPTY; // Empty the source square
}

int checkWinner(Game *game) {
    int redCount = 0, blackCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == RED)
                redCount++;
            else if (game->board[i][j] == BLACK)
                blackCount++;
        }
    }
    if (redCount == 0)
        return BLACK; // Black wins
    if (blackCount == 0)
        return RED; // Red wins
    return 0; // No winner yet
}

void switchTurn(Game *game) {
    game->turn = (game->turn == RED) ? BLACK : RED;
}

int main() {
    Game game;
    initializeBoard(&game);
    int fromRow, fromCol, toRow, toCol;

    while (1) {
        printBoard(&game);
        printf("%c's turn. Enter move (e.g., A3 B4): ", game.turn);
        char fCol, tCol;
        scanf(" %c%d %c%d", &fCol, &fromRow, &tCol, &toRow);
        fromCol = fCol - 'A';
        toCol = tCol - 'A';
        fromRow -= 1; // Adjust for zero-indexing
        toRow -= 1;

        if (isMoveValid(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            if (checkWinner(&game) != 0) {
                printf("Player %c wins!\n", (game.turn == RED) ? RED : BLACK);
                break;
            }
            switchTurn(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}