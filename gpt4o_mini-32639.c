//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'
#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                game->board[i][j] = PLAYER1;
            } else if ((i + j) % 2 != 0 && i > 4) {
                game->board[i][j] = PLAYER2;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->currentPlayer = PLAYER1;
}

void printBoard(Game *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) return 0;
    if (game->board[toRow][toCol] != EMPTY) return 0;
    if (game->currentPlayer == PLAYER1) {
        if (fromRow - toRow == 1 && (fromCol - toCol == 1 || fromCol - toCol == -1)) {
            return 1; // Normal move
        } else if (fromRow - toRow == 2 && (fromCol - toCol == 2 || fromCol - toCol == -2)) {
            // Jump move
            int midRow = (fromRow + toRow) / 2;
            int midCol = (fromCol + toCol) / 2;
            if (game->board[midRow][midCol] == PLAYER2) return 1; // Valid jump
        }
    } else {
        if (toRow - fromRow == 1 && (fromCol - toCol == 1 || fromCol - toCol == -1)) {
            return 1; // Normal move
        } else if (toRow - fromRow == 2 && (fromCol - toCol == 2 || fromCol - toCol == -2)) {
            // Jump move
            int midRow = (fromRow + toRow) / 2;
            int midCol = (fromCol + toCol) / 2;
            if (game->board[midRow][midCol] == PLAYER1) return 1; // Valid jump
        }
    }
    return 0;
}

void makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = EMPTY;
    if (abs(fromRow - toRow) == 2) {
        int midRow = (fromRow + toRow) / 2;
        int midCol = (fromCol + toCol) / 2;
        game->board[midRow][midCol] = EMPTY; // Remove the captured piece
    }
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}

int main() {
    Game game;
    initializeBoard(&game);
    int fromRow, fromCol, toRow, toCol;

    while (1) {
        printBoard(&game);
        printf("Player %c, enter your move (fromRow fromCol toRow toCol): ", game.currentPlayer);
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
        
        if (isMoveValid(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
    
    return 0;
}