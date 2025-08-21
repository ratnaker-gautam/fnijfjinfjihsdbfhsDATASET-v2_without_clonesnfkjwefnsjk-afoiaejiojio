//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'R'; // Red pieces
                } else {
                    board[i][j] = '.'; // Empty
                }
            } else {
                board[i][j] = ' '; // Not playable
            }
        }
    }
}

void printBoard() {
    printf("\n");
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(int startX, int startY, int endX, int endY, char player) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return false;
    if (board[endX][endY] != '.') return false;
    
    int direction = (player == 'R') ? -1 : 1;

    // Regular move
    if (startX + direction == endX && abs(startY - endY) == 1) return true;
    
    // Jump move
    if (startX + direction * 2 == endX && abs(startY - endY) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (board[middleX][middleY] != '.' && board[middleX][middleY] != player) return true;
    }
    
    return false;
}

void makeMove(int startX, int startY, int endX, int endY) {
    char player = board[startX][startY];
    board[endX][endY] = player;
    board[startX][startY] = '.';

    // Check for jump
    if (abs(startX - endX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        board[middleX][middleY] = '.';
    }
}

bool checkWin(char player) {
    char opponent = (player == 'R') ? 'B' : 'R';
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == opponent) return false;
        }
    }
    return true;
}

int main() {
    initializeBoard();
    char currentPlayer = 'R';
    int startX, startY, endX, endY;
    bool gameWon = false;

    while (!gameWon) {
        printBoard();
        printf("Player %c, enter your move (e.g., A3 B4): ", currentPlayer);
        char startCol, endCol;
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);
        startY = startCol - 'A';
        endY = endCol - 'A';
        startX = SIZE - startX; // Convert to array index
        endX = SIZE - endX; // Convert to array index

        if (isValidMove(startX, startY, endX, endY, currentPlayer)) {
            makeMove(startX, startY, endX, endY);
            if (checkWin(currentPlayer)) {
                gameWon = true;
                printf("Player %c wins the game!\n", currentPlayer);
            }
            currentPlayer = (currentPlayer == 'R') ? 'B' : 'R'; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    printBoard();
    return 0;
}