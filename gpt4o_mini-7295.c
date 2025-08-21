//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game *game) {
    memset(game->board, ' ', sizeof(game->board));
    for (int i = 0; i < 3; i++)
        for (int j = (i % 2); j < SIZE; j += 2)
            game->board[i][j] = 'B';
    for (int i = 5; i < 8; i++)
        for (int j = (i % 2); j < SIZE; j += 2)
            game->board[i][j] = 'R';
    game->currentPlayer = 'R'; // Red starts first
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", game->board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE)
        return 0; // Move out of bounds
    if (game->board[endRow][endCol] != ' ')
        return 0; // Target square not empty

    int dRow = endRow - startRow;
    int dCol = endCol - startCol;
    // Check for simple move
    if ((dRow == 1 || dRow == -1) && abs(dCol) == 1)
        return 1;

    // Check for capturing move
    if (abs(dRow) == 2 && abs(dCol) == 2) {
        int jumpRow = (startRow + endRow) / 2;
        int jumpCol = (startCol + endCol) / 2;
        if (game->board[jumpRow][jumpCol] != ' ' && 
            game->board[jumpRow][jumpCol] != game->currentPlayer)
            return 1; // Valid capture move
    }
    return 0; // Invalid move
}

void makeMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = ' ';
    // Capture logic
    if (abs(endRow - startRow) == 2) {
        int jumpRow = (startRow + endRow) / 2;
        int jumpCol = (startCol + endCol) / 2;
        game->board[jumpRow][jumpCol] = ' '; // Remove captured piece
    }
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == 'R') ? 'B' : 'R';
}

int getPlayerMove(Game *game, int *startRow, int *startCol, int *endRow, int *endCol) {
    char from[3], to[3];
    printf("Player %c, enter your move (e.g., A3 B4): ", game->currentPlayer);
    fgets(from, sizeof(from), stdin);
    if (sscanf(from, "%s %s", from, to) != 2) {
        printf("Invalid input. Try again.\n");
        return 0;
    }
    *startRow = from[1] - '1';
    *startCol = from[0] - 'A';
    *endRow = to[1] - '1';
    *endCol = to[0] - 'A';
    
    return isValidMove(game, *startRow, *startCol, *endRow, *endCol);
}

int main() {
    Game game;
    initializeBoard(&game);
    int startRow, startCol, endRow, endCol;

    while (1) {
        printBoard(&game);
        while (!getPlayerMove(&game, &startRow, &startCol, &endRow, &endCol)) {
            printf("Please enter a valid move.\n");
        }
        makeMove(&game, startRow, startCol, endRow, endCol);
        switchPlayer(&game);
    }

    return 0;
}