//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, RED, BLACK } Piece;
typedef enum { NONE, RED_WIN, BLACK_WIN } GameState;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    GameState state;
} CheckersGame;

void initializeBoard(CheckersGame *game) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if ((row + col) % 2 != 0 && row < 3) {
                game->board[row][col] = BLACK;
            } else if ((row + col) % 2 != 0 && row > 4) {
                game->board[row][col] = RED;
            } else {
                game->board[row][col] = EMPTY;
            }
        }
    }
    game->state = NONE;
}

void printBoard(CheckersGame *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (game->board[row][col] == EMPTY) {
                printf(". ");
            } else if (game->board[row][col] == RED) {
                printf("R ");
            } else {
                printf("B ");
            }
        }
        printf("\n");
    }
}

int isMoveValid(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0; // Move is out of bounds
    }
    if (game->board[toRow][toCol] != EMPTY) {
        return 0; // Target square is not empty
    }
    if (game->board[fromRow][fromCol] == EMPTY) {
        return 0; // No piece to move
    }
    Piece piece = game->board[fromRow][fromCol];
    if (piece == RED) {
        return (toRow == fromRow + 1 && (toCol == fromCol - 1 || toCol == fromCol + 1));
    } else if (piece == BLACK) {
        return (toRow == fromRow - 1 && (toCol == fromCol - 1 || toCol == fromCol + 1));
    }
    return 0;
}

void makeMove(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = EMPTY;
}

void checkForWin(CheckersGame *game) {
    int redCount = 0, blackCount = 0;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (game->board[row][col] == RED) {
                redCount++;
            } else if (game->board[row][col] == BLACK) {
                blackCount++;
            }
        }
    }
    
    if (redCount == 0) {
        game->state = BLACK_WIN;
    } else if (blackCount == 0) {
        game->state = RED_WIN;
    }
}

int main() {
    CheckersGame game;
    initializeBoard(&game);
    int fromRow, fromCol, toRow, toCol;

    while (game.state == NONE) {
        printBoard(&game);
        printf("Enter your move (fromRow fromCol toRow toCol): ");
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
        
        if (isMoveValid(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            checkForWin(&game);
        } else {
            printf("Invalid move, please try again.\n");
        }
    }

    printBoard(&game);
    if (game.state == RED_WIN) {
        printf("Red wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}