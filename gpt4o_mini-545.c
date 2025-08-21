//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '

char board[SIZE][SIZE];

void initializeBoard() {
    char initialBoard[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
    };
    memcpy(board, initialBoard, sizeof(initialBoard));
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------\n");
}

int isMoveValid(int startRow, int startCol, int endRow, int endCol) {
    // Check for basic move validity (no complex rules applied)
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0; // out of bounds
    }
    if (board[startRow][startCol] == EMPTY) {
        return 0; // no piece to move
    }
    // Basic rule: cannot capture own pieces
    if ((board[endRow][endCol] != EMPTY) && 
        ((board[startRow][startCol] >= 'a' && board[endRow][endCol] >= 'a') ||
         (board[startRow][startCol] <= 'Z' && board[endRow][endCol] <= 'Z'))) {
        return 0; // cannot capture own piece
    }
    return 1; // move is valid
}

void makeMove(int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = EMPTY;
}

void getMove(char player) {
    char move[5];
    printf("Player %c, enter your move (e.g. e2 e4): ", player);
    fgets(move, sizeof(move), stdin);
    
    int startCol = move[0] - 'a';
    int startRow = 8 - (move[1] - '0');
    int endCol = move[3] - 'a';
    int endRow = 8 - (move[4] - '0');
    
    if (isMoveValid(startRow, startCol, endRow, endCol)) {
        makeMove(startRow, startCol, endRow, endCol);
    } else {
        printf("Invalid move. Try again.\n");
        getMove(player);
    }
}

int main() {
    char currentPlayer = 'X';
    initializeBoard();
    
    while (1) {
        printBoard();
        getMove(currentPlayer);
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch player
    }
    
    return 0;
}