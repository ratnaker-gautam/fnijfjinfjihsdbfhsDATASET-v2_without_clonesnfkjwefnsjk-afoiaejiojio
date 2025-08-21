//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[SIZE][SIZE];

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board[i][j] = PLAYER2;
                } else {
                    board[i][j] = ' ';
                }
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard() {
    printf("  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isMoveValid(int startX, int startY, int endX, int endY) {
    int direction = (board[startX][startY] == PLAYER1) ? 1 : -1;
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0;
    if (board[endX][endY] != ' ') return 0;
    if (startX + direction == endX && abs(startY - endY) == 1) return 1;
    if (startX + 2 * direction == endX && abs(startY - endY) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        if (board[middleX][middleY] != ' ' && board[middleX][middleY] != board[startX][startY]) return 1;
    }
    return 0;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
    // Check for captures
    if (abs(startX - endX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        board[middleX][middleY] = ' ';
    }
}

int main() {
    int startX, startY, endX, endY;
    char startCol, endCol;
    initializeBoard();
    
    while (1) {
        printBoard();
        printf("Enter your move (e.g., A1 B2): ");
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);
        startY = startCol - 'A';
        endY = endCol - 'A';
        startX--; endX--; // Adjusting for zero-based index

        if (isMoveValid(startX, startY, endX, endY)) {
            makeMove(startX, startY, endX, endY);
        } else {
            printf("Invalid move, try again!\n");
        }
    }
    return 0;
}