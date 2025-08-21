//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY ' '

char board[BOARD_SIZE][BOARD_SIZE];
char currentPlayer;

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == 1) board[i][j] = WHITE;     // White pieces
            else if (i == 6) board[i][j] = BLACK; // Black pieces
            else board[i][j] = EMPTY;             // Empty squares
        }
    }
}

void displayBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return false;
    if (board[endX][endY] != EMPTY && board[endX][endY] == board[startX][startY]) return false;
    
    // Basic rules for moving pieces (only pawns for this example)
    if (board[startX][startY] == WHITE) { // White pawn
        if (startX == 1 && endX == startX + 2 && startY == endY && board[startX + 1][startY] == EMPTY) return true; // initial move
        if (endX == startX + 1 && startY == endY && board[endX][endY] == EMPTY) return true; // forward move
        if (endX == startX + 1 && (endY == startY - 1 || endY == startY + 1) && board[endX][endY] == BLACK) return true; // capture
    } else if (board[startX][startY] == BLACK) { // Black pawn
        if (startX == 6 && endX == startX - 2 && startY == endY && board[startX - 1][startY] == EMPTY) return true; // initial move
        if (endX == startX - 1 && startY == endY && board[endX][endY] == EMPTY) return true; // forward move
        if (endX == startX - 1 && (endY == startY - 1 || endY == startY + 1) && board[endX][endY] == WHITE) return true; // capture
    }
    return false;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
}

void getInput(char *input) {
    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, 10, stdin);
}

void parseInput(char *input, int *startX, int *startY, int *endX, int *endY) {
    char start[3], end[3];
    sscanf(input, "%s %s", start, end);
    *startX = 8 - (start[1] - '0');
    *startY = start[0] - 'a';
    *endX = 8 - (end[1] - '0');
    *endY = end[0] - 'a';
}

int main() {
    char input[10];
    int startX, startY, endX, endY;

    currentPlayer = WHITE;
    initializeBoard();

    while (true) {
        displayBoard();
        getInput(input);
        parseInput(input, &startX, &startY, &endX, &endY);

        if (isValidMove(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
            switchPlayer();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}