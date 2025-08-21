//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char initialPosition[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(chessBoard->board, initialPosition, sizeof(initialPosition));
}

void printBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    // Simplified movement validation
    char piece = chessBoard->board[startRow][startCol];
    if (piece == ' ') return 0;

    if (piece == 'P') {
        if (startCol == endCol && endRow == startRow - 1 && chessBoard->board[endRow][endCol] == ' ') return 1;
    } else if (piece == 'p') {
        if (startCol == endCol && endRow == startRow + 1 && chessBoard->board[endRow][endCol] == ' ') return 1;
    }
    // Additional rules for other pieces would go here

    return 0;
}

void makeMove(ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    if (isMoveValid(chessBoard, startRow, startCol, endRow, endCol)) {
        chessBoard->board[endRow][endCol] = chessBoard->board[startRow][startCol];
        chessBoard->board[startRow][startCol] = ' ';
    } else {
        printf("Invalid move\n");
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);

    printBoard(&chessBoard);

    while (1) {
        char move[10];
        printf("Enter your move (e.g. e2 e4): ");
        fgets(move, sizeof(move), stdin);
        if (strcmp(move, "exit\n") == 0) break;

        int startRow = 8 - (move[1] - '0');
        int startCol = move[0] - 'a';
        int endRow = 8 - (move[4] - '0');
        int endCol = move[3] - 'a';

        makeMove(&chessBoard, startRow, startCol, endRow, endCol);
        printBoard(&chessBoard);
    }

    return 0;
}