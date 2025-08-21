//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} GameBoard;

void initializeBoard(GameBoard *game) {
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
}

void printBoard(GameBoard *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
            case EMPTY: 
                printf("- ");
                break;
            case PLAYER1: 
                printf("X ");
                break;
            case PLAYER2: 
                printf("O ");
                break;
            }
        }
        printf("\n");
    }
}

bool isValidMove(GameBoard *game, int startRow, int startCol, int endRow, int endCol, Piece currentPlayer) {
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) return false; 
    if (game->board[endRow][endCol] != EMPTY) return false;  
    
    int rowDiff = endRow - startRow;
    int colDiff = endCol - startCol;

    if (currentPlayer == PLAYER1 && rowDiff == 1 && (colDiff == 1 || colDiff == -1)) {
        return true;
    } else if (currentPlayer == PLAYER2 && rowDiff == -1 && (colDiff == 1 || colDiff == -1)) {
        return true;
    } else if (currentPlayer == PLAYER1 && rowDiff == 2 && (colDiff == 2 || colDiff == -2) &&
              game->board[startRow + 1][startCol + (colDiff > 0 ? 1 : -1)] == PLAYER2) {
        return true;
    } else if (currentPlayer == PLAYER2 && rowDiff == -2 && (colDiff == 2 || colDiff == -2) &&
              game->board[startRow - 1][startCol + (colDiff > 0 ? 1 : -1)] == PLAYER1) {
        return true;
    }
    
    return false;
}

void movePiece(GameBoard *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = EMPTY;

    if (abs(endRow - startRow) == 2) {
        int capturedRow = (startRow + endRow) / 2;
        int capturedCol = (startCol + endCol) / 2;
        game->board[capturedRow][capturedCol] = EMPTY;
    }
}

int main() {
    GameBoard game;
    initializeBoard(&game);

    Piece currentPlayer = PLAYER1;
    char input[10];
    int startRow, startCol, endRow, endCol;

    while (true) {
        printBoard(&game);
        printf("Player %d's turn. Enter move (e.g. A3 B4): ", currentPlayer == PLAYER1 ? 1 : 2);
        fgets(input, sizeof(input), stdin);

        startCol = input[0] - 'A'; 
        startRow = input[1] - '1'; 
        endCol = input[3] - 'A'; 
        endRow = input[4] - '1';

        if (isValidMove(&game, startRow, startCol, endRow, endCol, currentPlayer)) {
            movePiece(&game, startRow, startCol, endRow, endCol);
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}