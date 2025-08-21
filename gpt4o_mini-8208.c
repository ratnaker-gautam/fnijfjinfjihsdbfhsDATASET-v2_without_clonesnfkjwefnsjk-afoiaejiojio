//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *cb);
void displayBoard(ChessBoard *cb);
int isValidMove(ChessBoard *cb, int startRow, int startCol, int endRow, int endCol);
void movePiece(ChessBoard *cb, int startRow, int startCol, int endRow, int endCol);
void aiMove(ChessBoard *cb);

int main() {
    ChessBoard cb;
    initializeBoard(&cb);
    displayBoard(&cb);

    while (1) {
        int startRow, startCol, endRow, endCol;
        printf("Enter your move (startRow startCol endRow endCol): ");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (isValidMove(&cb, startRow, startCol, endRow, endCol)) {
            movePiece(&cb, startRow, startCol, endRow, endCol);
            displayBoard(&cb);
            aiMove(&cb);
            displayBoard(&cb);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }

    return 0;
}

void initializeBoard(ChessBoard *cb) {
    char setup[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cb->board[i][j] = setup[i][j];
        }
    }
}

void displayBoard(ChessBoard *cb) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(ChessBoard *cb, int startRow, int startCol, int endRow, int endCol) {
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0; // Out of bounds
    }
    char piece = cb->board[startRow][startCol];
    if (piece == ' ' || (endRow == startRow && endCol == startCol)) {
        return 0; // No piece or no move
    }
    return 1; // Valid move for simplicity
}

void movePiece(ChessBoard *cb, int startRow, int startCol, int endRow, int endCol) {
    char piece = cb->board[startRow][startCol];
    cb->board[startRow][startCol] = ' ';
    cb->board[endRow][endCol] = piece;
}

void aiMove(ChessBoard *cb) {
    srand(time(NULL));
    int startRow, startCol, endRow, endCol;
    do {
        startRow = rand() % SIZE;
        startCol = rand() % SIZE;
        endRow = rand() % SIZE;
        endCol = rand() % SIZE;
    } while (!isValidMove(cb, startRow, startCol, endRow, endCol));
    
    printf("AI moves piece from (%d, %d) to (%d, %d).\n", startRow, startCol, endRow, endCol);
    movePiece(cb, startRow, startCol, endRow, endCol);
}