//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initBoard(ChessBoard *cb) {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' },
        { 'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p' },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P' },
        { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' }
    };
    memcpy(cb->board, initial, sizeof(initial));
}

void displayBoard(ChessBoard *cb) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cb->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int endX, int endY, ChessBoard *cb) {
    char piece = cb->board[startX][startY];
    // Simplified rules: Only allow moving to an empty space.
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    if (cb->board[endX][endY] != EMPTY) {
        return 0; // Can't capture pieces in this example.
    }
    return 1;
}

void movePiece(int startX, int startY, int endX, int endY, ChessBoard *cb) {
    if (isValidMove(startX, startY, endX, endY, cb)) {
        cb->board[endX][endY] = cb->board[startX][startY];
        cb->board[startX][startY] = EMPTY;
    } else {
        printf("Invalid move from (%d,%d) to (%d,%d)\n", startX, startY, endX, endY);
    }
}

int main() {
    ChessBoard cb;
    initBoard(&cb);
    displayBoard(&cb);

    char command[100];
    while (1) {
        printf("Enter your move (e.g., e2 e4) or 'exit': ");
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        int startX = 8 - (command[1] - '0'); // Convert row from 1-8 to 0-7
        int startY = command[0] - 'a';        // Convert column from 'a'-'h' to 0-7
        int endX = 8 - (command[4] - '0');   // Convert row from 1-8 to 0-7
        int endY = command[3] - 'a';          // Convert column from 'a'-'h' to 0-7

        movePiece(startX, startY, endX, endY, &cb);
        displayBoard(&cb);
    }

    return 0;
}