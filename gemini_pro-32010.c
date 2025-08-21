//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int color;
    Position position;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void printBoard() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].color) {
                case WHITE:
                    printf(" W ");
                    break;
                case BLACK:
                    printf(" B ");
                    break;
                case EMPTY:
                    printf(" . ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].color = EMPTY;
        }
    }

    // Place the pieces
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i % 2 == 0) {
                board[i][j].color = WHITE;
            } else {
                board[i][j].color = BLACK;
            }
        }
    }

    // Print the board
    printBoard();

    return 0;
}