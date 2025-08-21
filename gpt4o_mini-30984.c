//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    bool whiteToMove;
} ChessGame;

void initializeBoard(ChessGame *game);
void printBoard(const ChessGame *game);
bool isValidMove(const ChessGame *game, int startRow, int startCol, int endRow, int endCol);
void makeMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol);
bool isCheck(const ChessGame *game, bool isWhite);
bool isCheckmate(const ChessGame *game, bool isWhite);
void playGame(ChessGame *game);

int main() {
    ChessGame game;
    initializeBoard(&game);
    playGame(&game);
    return 0;
}

void initializeBoard(ChessGame *game) {
    const char initialBoard[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    memcpy(game->board, initialBoard, SIZE * SIZE);
    game->whiteToMove = true;
}

void printBoard(const ChessGame *game) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(const ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    // Implement basic rules for piece movement (not complete)
    
    char piece = game->board[startRow][startCol];
    if (piece == ' ' || (game->whiteToMove && piece >= 'a') || (!game->whiteToMove && piece <= 'Z')) {
        return false;
    }
    
    // Checking range (simplified)
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return false;
    }
    
    return true;  // This simplistic version returns true for valid positions
}

void makeMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    char piece = game->board[startRow][startCol];
    game->board[endRow][endCol] = piece;
    game->board[startRow][startCol] = ' ';
    game->whiteToMove = !game->whiteToMove;
}

bool isCheck(const ChessGame *game, bool isWhite) {
    // Checking if the king is in check (simplified)
    // Not implemented, add logic according to chess rules
    return false;
}

bool isCheckmate(const ChessGame *game, bool isWhite) {
    return isCheck(game, isWhite) && !isCheck(game, !isWhite);
}

void playGame(ChessGame *game) {
    int startRow, startCol, endRow, endCol;
    while (true) {
        printBoard(game);
        printf("%s to move. Enter move (start row, start col, end row, end col): ", 
               game->whiteToMove ? "White" : "Black");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);
        
        if (isValidMove(game, startRow, startCol, endRow, endCol)) {
            makeMove(game, startRow, startCol, endRow, endCol);
            if (isCheckmate(game, !game->whiteToMove)) {
                printf("%s wins!\n", game->whiteToMove ? "Black" : "White");
                break;
            }
            if (isCheck(game, game->whiteToMove)) {
                printf("%s is in check!\n", game->whiteToMove ? "White" : "Black");
            }
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}