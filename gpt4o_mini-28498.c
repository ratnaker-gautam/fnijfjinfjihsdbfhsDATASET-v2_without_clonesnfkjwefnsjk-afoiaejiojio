//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE] = {
    {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};

void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Add more complex logic for different pieces later
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE || 
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    if (board[startX][startY] == ' ') {
        return 0;
    }
    if (board[endX][endY] != ' ' && ((board[startX][startY] >= 'A' && board[endX][endY] >= 'A') ||
        (board[startX][startY] <= 'Z' && board[endX][endY] <= 'Z'))) {
        return 0;
    }
    return 1; 
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
}

void aiMove() {
    int startX, startY, endX, endY;
    while (1) {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        endX = rand() % BOARD_SIZE;
        endY = rand() % BOARD_SIZE;
        if (isValidMove(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
            break;
        }
    }
}

void playerMove() {
    int startX, startY, endX, endY;
    printf("Enter your move (format: x1 y1 x2 y2): ");
    scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
    if (isValidMove(startX, startY, endX, endY)) {
        makeMove(startX, startY, endX, endY);
    } else {
        printf("Invalid move, try again.\n");
        playerMove();
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    while (1) {
        printBoard();
        playerMove();
        printBoard();
        aiMove();
    }
    return 0;
}