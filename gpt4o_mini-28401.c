//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard* cb) {
    const char* initialPosition[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(cb->board[i], initialPosition[i], BOARD_SIZE);
    }
}

void printBoard(const ChessBoard* cb) {
    printf("  a b c d e f g h\n");
    printf(" +-----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +-----------------\n");
}

int isValidMove(char piece, int startRow, int startCol, int endRow, int endCol) {
    if (piece == 'P') return (endRow == startRow - 1 && endCol == startCol) || (endRow == startRow - 1 && abs(endCol - startCol) == 1);
    if (piece == 'p') return (endRow == startRow + 1 && endCol == startCol) || (endRow == startRow + 1 && abs(endCol - startCol) == 1);
    return 1; // Simplistically accepting moves for demonstration
}

void makeMove(ChessBoard* cb, int startRow, int startCol, int endRow, int endCol) {
    char piece = cb->board[startRow][startCol];
    if (isValidMove(piece, startRow, startCol, endRow, endCol)) {
        cb->board[endRow][endCol] = piece;
        cb->board[startRow][startCol] = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

int evaluateBoard(const ChessBoard* cb) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = cb->board[i][j];
            if (piece == 'P') score += 1; // Pawn
            if (piece == 'p') score -= 1; // Pawn
            // Add further evaluation for other pieces if necessary
        }
    }
    return score;
}

void playGame() {
    ChessBoard cb;
    initializeBoard(&cb);
    printBoard(&cb);

    while (1) {
        int startRow, startCol, endRow, endCol;
        char startFile, endFile;

        printf("Enter your move (e.g., e2 e4): ");
        scanf(" %c%d %c%d", &startFile, &startRow, &endFile, &endRow);

        startCol = startFile - 'a';
        endCol = endFile - 'a';

        // Adjust for 0 indexed array
        startRow = BOARD_SIZE - startRow;
        endRow = BOARD_SIZE - endRow;

        makeMove(&cb, startRow, startCol, endRow, endCol);
        printBoard(&cb);

        int score = evaluateBoard(&cb);
        printf("Current board evaluation score: %d\n\n", score);
    }
}

int main() {
    playGame();
    return 0;
}