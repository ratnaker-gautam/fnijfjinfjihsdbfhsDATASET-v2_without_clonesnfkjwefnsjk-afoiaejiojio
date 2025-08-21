//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} Checkers;

void initializeBoard(Checkers *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R'; // Red pieces
                } else {
                    game->board[i][j] = '.'; // Empty square
                }
            } else {
                game->board[i][j] = ' ';
            }
        }
    }
}

void printBoard(Checkers *game) {
    printf("   A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(char piece, int srcRow, int srcCol, int destRow, int destCol) {
    int rowDiff = destRow - srcRow;
    int colDiff = destCol - srcCol;
    if (piece == 'R' && rowDiff == -1 && abs(colDiff) == 1) return true; // Red moves up
    if (piece == 'B' && rowDiff == 1 && abs(colDiff) == 1) return true; // Black moves down
    if (piece == 'R' && rowDiff == -2 && abs(colDiff) == 2) return true; // Jumping
    if (piece == 'B' && rowDiff == 2 && abs(colDiff) == 2) return true; // Jumping
    return false;
}

void movePiece(Checkers *game, int srcRow, int srcCol, int destRow, int destCol) {
    char piece = game->board[srcRow][srcCol];
    game->board[destRow][destCol] = piece;
    game->board[srcRow][srcCol] = ' ';
    // If it's a jump, remove the captured piece
    if (abs(destRow - srcRow) == 2) {
        int jumpedRow = (srcRow + destRow) / 2;
        int jumpedCol = (srcCol + destCol) / 2;
        game->board[jumpedRow][jumpedCol] = ' ';
    }
}

bool hasValidMoves(Checkers *game, char piece) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == piece) {
                for (int dr = -2; dr <= 2; dr++) {
                    for (int dc = -2; dc <= 2; dc++) {
                        if (isValidMove(piece, i, j, i + dr, j + dc)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void playGame() {
    Checkers game;
    initializeBoard(&game);
    char currentPlayer = 'R';
    bool gameOver = false;

    printf("Ah, what tragedy shall unfold on this checkers board!\n");
    
    while (!gameOver) {
        printBoard(&game);
        printf("It is the turn of %s! (Player %c)\n", currentPlayer == 'R' ? "Romeo" : "Juliet", currentPlayer);
        
        char srcCol, destCol;
        int srcRow, destRow;
        printf("Choose your move (e.g., B2 B3): ");
        scanf(" %c%d %c%d", &srcCol, &srcRow, &destCol, &destRow);
        
        srcCol -= 'A'; srcRow -= 1;
        destCol -= 'A'; destRow -= 1;

        if (isValidMove(game.board[srcRow][srcCol], srcRow, srcCol, destRow, destCol)) {
            movePiece(&game, srcRow, srcCol, destRow, destCol);
            if (!hasValidMoves(&game, currentPlayer)) {
                printf("Ah, sweet tragedy! Player %c has no more moves left!\n", currentPlayer);
                gameOver = true;
            }
            currentPlayer = (currentPlayer == 'R') ? 'B' : 'R'; // Switch players
        } else {
            printf("Alas, the move is invalid! Choose wisely, dear lover!\n");
        }
    }
    
    printf("The game has come to a sorrowful end!\n");
}

int main() {
    playGame();
    return 0;
}