//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'A'
#define PLAYER2 'B'

typedef struct {
    char board[SIZE][SIZE];
} Game;

void initializeBoard(Game *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER2;
                }
            }
        }
    }
}

void printBoard(Game *game) {
    printf("Post-Apocalyptic Checkers Board:\n");
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int startRow, int startCol, int targetRow, int targetCol, char player, Game *game) {
    if (targetRow < 0 || targetRow >= SIZE || targetCol < 0 || targetCol >= SIZE) return false;
    if (game->board[targetRow][targetCol] != EMPTY) return false;

    int rowDifference = targetRow - startRow;
    int colDifference = abs(targetCol - startCol);

    if (player == PLAYER1) {
        return (rowDifference == 1 || (rowDifference == 2 && game->board[startRow + 1][startCol + (targetCol > startCol ? 1 : -1)] == PLAYER2))
            && colDifference == 1;
    } else { // PLAYER2
        return (rowDifference == -1 || (rowDifference == -2 && game->board[startRow - 1][startCol + (targetCol > startCol ? 1 : -1)] == PLAYER1))
            && colDifference == 1;
    }
}

void movePiece(int startRow, int startCol, int targetRow, int targetCol, Game *game) {
    game->board[targetRow][targetCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = EMPTY;

    // Capture logic
    if (abs(targetRow - startRow) == 2) {
        game->board[(startRow + targetRow) / 2][(startCol + targetCol) / 2] = EMPTY;
    }
}

bool isGameOver(Game *game) {
    bool player1Exists = false;
    bool player2Exists = false;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1Exists = true;
            if (game->board[i][j] == PLAYER2) player2Exists = true;
        }
    }
    return !(player1Exists && player2Exists);
}

int main() {
    Game game;
    initializeBoard(&game);
    int startRow, startCol, targetRow, targetCol;
    char currentPlayer = PLAYER1;

    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %c, enter your move (e.g., 1A 2B): ", currentPlayer);
        char start[3], target[3];
        scanf("%s %s", start, target);
        
        startRow = start[0] - '1';
        startCol = start[1] - 'A';
        targetRow = target[0] - '1';
        targetCol = target[1] - 'A';

        if (isValidMove(startRow, startCol, targetRow, targetCol, currentPlayer, &game)) {
            movePiece(startRow, startCol, targetRow, targetCol, &game);
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch players
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    printf("Game Over! ");
    if (currentPlayer == PLAYER1) {
        printf("Player B wins!\n");
    } else {
        printf("Player A wins!\n");
    }

    return 0;
}