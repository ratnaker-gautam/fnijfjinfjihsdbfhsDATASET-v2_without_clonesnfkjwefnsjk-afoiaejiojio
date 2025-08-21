//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} CheckersBoard;

void initializeBoard(CheckersBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->board[i][j] = EMPTY;
            if ((i + j) % 2 != 0) { // Only set pieces on dark squares
                if (i < 3) {
                    board->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board->board[i][j] = PLAYER2;
                }
            }
        }
    }
}

void printBoard(CheckersBoard *board) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            switch (board->board[i][j]) {
                case EMPTY:
                    printf(". ");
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

int isMoveValid(CheckersBoard *board, int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE)
        return 0; // Out of bounds
    if (board->board[endX][endY] != EMPTY)
        return 0; // Target square is not empty
    if ((startX + startY) % 2 == (endX + endY) % 2)
        return 0; // Must move to opposite color square

    int dx = endX - startX;
    int dy = endY - startY;

    if (abs(dx) == 1 && abs(dy) == 1) {
        return 1; // Simple move
    } else if (abs(dx) == 2 && abs(dy) == 2) {
        // Jumping move
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (board->board[midX][midY] != EMPTY && board->board[midX][midY] != board->board[startX][startY])
            return 1; // Can jump over opponent
    }

    return 0;
}

void makeMove(CheckersBoard *board, int startX, int startY, int endX, int endY) {
    board->board[endX][endY] = board->board[startX][startY];
    board->board[startX][startY] = EMPTY;

    // Remove jumped piece if it was a jump move
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        board->board[midX][midY] = EMPTY;
    }
}

int main() {
    CheckersBoard board;
    initializeBoard(&board);
    printBoard(&board);

    int startX, startY, endX, endY;
    int currentPlayer = PLAYER1;

    while (1) {
        printf("Player %d's turn. Enter move (startX startY endX endY): ", currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isMoveValid(&board, startX, startY, endX, endY)) {
            makeMove(&board, startX, startY, endX, endY);
            printBoard(&board);
            // Switch players
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}