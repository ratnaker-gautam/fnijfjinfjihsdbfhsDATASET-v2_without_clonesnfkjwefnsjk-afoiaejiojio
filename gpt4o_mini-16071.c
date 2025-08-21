//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    memset(board, EMPTY, sizeof(board));
    // Place initial pieces for demonstration.
    board[0][0] = BLACK; board[0][1] = WHITE; board[0][2] = BLACK; board[0][3] = WHITE;
    board[1][0] = WHITE; board[1][1] = BLACK; board[1][2] = WHITE; board[1][3] = BLACK;
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("[%c]", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Basic validity check for this example.
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Move out of bounds.
    }
    if (board[endX][endY] != EMPTY && board[endX][endY] == board[startX][startY]) {
        return 0; // Can't move to a square occupied by the same color.
    }
    return 1; // Valid move.
}

void aiMove() {
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            if (board[x][y] == BLACK) {
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue; // Skip the same square.
                        int newX = x + dx;
                        int newY = y + dy;
                        if (isValidMove(x, y, newX, newY)) {
                            if (board[newX][newY] == WHITE) { // Prioritize capturing
                                board[newX][newY] = board[x][y]; // Move piece
                                board[x][y] = EMPTY; // Clear old position
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

void playerMove() {
    int startX, startY, endX, endY;
    printf("Enter your move (startX startY endX endY): ");
    scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = EMPTY;
    } else {
        printf("Invalid move. Try again.\n");
    }
}

int main() {
    initBoard();
    printBoard();

    while (1) {
        playerMove();
        printBoard();
        aiMove();
        printBoard();
    }

    return 0;
}