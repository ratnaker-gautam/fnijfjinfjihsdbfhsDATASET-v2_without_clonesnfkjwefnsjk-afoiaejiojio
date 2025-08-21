//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} CheckersGame;

void initializeBoard(CheckersGame *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) { // Only fill black squares.
                if (i < 3) {
                    game->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER2;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->currentPlayer = PLAYER1; // Player 1 starts the game
}

void printBoard(CheckersGame *game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return 0; // Move is out of bounds
    }
    if (game->board[toRow][toCol] != EMPTY) {
        return 0; // Target square is not empty
    }
    int moveDist = abs(toRow - fromRow);
    int colDist = abs(toCol - fromCol);
    if (moveDist == 1 && colDist == 1) {
        return 1; // Normal move
    }
    if (moveDist == 2 && colDist == 2) {
        // Jump over an opponent's piece
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        char midPiece = game->board[midRow][midCol];
        if (midPiece != EMPTY && midPiece != game->currentPlayer) {
            return 1; // Valid jump
        }
    }
    return 0;
}

void makeMove(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = EMPTY;

    // Check if jump occurred
    if (abs(toRow - fromRow) == 2) {
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        game->board[midRow][midCol] = EMPTY; // Remove jumped piece
    }
}

void changePlayer(CheckersGame *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}

int isGameOver(CheckersGame *game) {
    int player1Count = 0, player2Count = 0;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1Count++;
            if (game->board[i][j] == PLAYER2) player2Count++;
        }
    }
    
    return (player1Count == 0 || player2Count == 0);
}

void getMove(int *fromRow, int *fromCol, int *toRow, int *toCol) {
    char from[3], to[3];
    printf("Enter your move (e.g., A3 B4): ");
    scanf("%2s %2s", from, to);
    
    *fromCol = from[0] - 'A';
    *fromRow = from[1] - '1';
    *toCol = to[0] - 'A';
    *toRow = to[1] - '1';
}

int main() {
    CheckersGame game;
    initializeBoard(&game);

    while (!isGameOver(&game)) {
        printBoard(&game);
        int fromRow, fromCol, toRow, toCol;

        do {
            getMove(&fromRow, &fromCol, &toRow, &toCol);
        } while (!isValidMove(&game, fromRow, fromCol, toRow, toCol));

        makeMove(&game, fromRow, fromCol, toRow, toCol);
        changePlayer(&game);
    }

    printf("Game Over! Player %c wins!\n", (game.currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1);
    return 0;
}