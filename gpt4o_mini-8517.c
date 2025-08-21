//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int whiteCount;
    int blackCount;
} Game;

void initializeGame(Game *game) {
    // Initialize empty board
    for (int row = 0; row < BOARD_SIZE; row++)
        for (int col = 0; col < BOARD_SIZE; col++)
            game->board[row][col] = EMPTY;

    // Place pieces on the board
    for (int row = 0; row < 3; row++)
        for (int col = (row % 2); col < BOARD_SIZE; col += 2)
            game->board[row][col] = BLACK;

    for (int row = 5; row < 8; row++)
        for (int col = (row % 2); col < BOARD_SIZE; col += 2)
            game->board[row][col] = WHITE;

    game->whiteCount = 12;
    game->blackCount = 12;
}

void printBoard(Game *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int srcRow, int srcCol, int destRow, int destCol, char player) {
    if (destRow < 0 || destRow >= BOARD_SIZE || destCol < 0 || destCol >= BOARD_SIZE)
        return 0; // Out of bounds

    if (game->board[destRow][destCol] != EMPTY)
        return 0; // Not an empty square

    int direction = (player == WHITE) ? -1 : 1;
    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;

    if (rowDiff == direction && abs(colDiff) == 1)
        return 1; // Simple move

    if (rowDiff == 2 * direction && abs(colDiff) == 2) {
        int jumpRow = srcRow + direction;
        int jumpCol = srcCol + (colDiff > 0 ? 1 : -1);
        if (game->board[jumpRow][jumpCol] != EMPTY && game->board[jumpRow][jumpCol] != player)
            return 2; // Jump move
    }

    return 0; // Invalid move
}

void movePiece(Game *game, int srcRow, int srcCol, int destRow, int destCol, char player) {
    game->board[destRow][destCol] = player;
    game->board[srcRow][srcCol] = EMPTY;

    // Handle jumping
    if (abs(destRow - srcRow) == 2) {
        int jumpRow = (srcRow + destRow) / 2;
        int jumpCol = (srcCol + destCol) / 2;
        game->board[jumpRow][jumpCol] = EMPTY;
        if (player == WHITE)
            game->blackCount--;
        else
            game->whiteCount--;
    }
}

int main() {
    Game game;
    initializeGame(&game);
    char currentPlayer = WHITE;

    while (game.whiteCount > 0 && game.blackCount > 0) {
        printBoard(&game);
        printf("Current player: %c, Enter move (srcRow srcCol destRow destCol): ", currentPlayer);
        
        int srcRow, srcCol, destRow, destCol;
        scanf("%d %d %d %d", &srcRow, &srcCol, &destRow, &destCol);

        if (isValidMove(&game, srcRow, srcCol, destRow, destCol, currentPlayer)) {
            movePiece(&game, srcRow, srcCol, destRow, destCol, currentPlayer);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printBoard(&game);
    printf("Game Over! %s wins!\n", (game.whiteCount == 0) ? "Black" : "White");
    return 0;
}