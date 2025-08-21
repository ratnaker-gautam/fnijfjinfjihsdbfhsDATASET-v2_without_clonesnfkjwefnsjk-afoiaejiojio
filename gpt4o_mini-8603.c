//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Function declarations
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY);
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY);
int isGameOver(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    displayBoard(board);

    int playerTurn = 0;
    int srcX, srcY, destX, destY;

    while (!isGameOver(board)) {
        printf("Player %d's turn. Enter move (srcX srcY destX destY): ", playerTurn + 1);
        scanf("%d %d %d %d", &srcX, &srcY, &destX, &destY);

        if (isValidMove(board, srcX, srcY, destX, destY)) {
            makeMove(board, srcX, srcY, destX, destY);
            displayBoard(board);
            playerTurn = (playerTurn + 1) % 2;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printf("Game Over!\n");
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'B'; // Black pieces
            } else if (i > 4) {
                board[i][j] = 'R'; // Red pieces
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY) {
    if (srcX < 0 || srcX >= BOARD_SIZE || srcY < 0 || srcY >= BOARD_SIZE ||
        destX < 0 || destX >= BOARD_SIZE || destY < 0 || destY >= BOARD_SIZE) {
        return 0;
    }
    if (board[srcX][srcY] == ' ' || board[destX][destY] != ' ') {
        return 0;
    }
    int dx = abs(destX - srcX);
    int dy = abs(destY - srcY);
    // Check if move is diagonal and within one square
    if (dx == 1 && dy == 1) {
        return 1;
    }
    // Other rules like jumping over pieces can be implemented here
    return 0;
}

void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int srcX, int srcY, int destX, int destY) {
    board[destX][destY] = board[srcX][srcY];
    board[srcX][srcY] = ' ';
}

int isGameOver(char board[BOARD_SIZE][BOARD_SIZE]) {
    int blackCount = 0, redCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'B') blackCount++;
            if (board[i][j] == 'R') redCount++;
        }
    }
    return blackCount == 0 || redCount == 0;
}