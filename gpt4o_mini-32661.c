//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            board[i][j] = initial[i][j];
}

void printBoard() {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Simplified validation: check bounds and not moving onto own piece
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Move out of bounds
    }
    return 1; // For simplicity, we only check bounds
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

void aiMove() {
    int startX, startY, endX, endY;
    do {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        endX = rand() % BOARD_SIZE;
        endY = rand() % BOARD_SIZE;
    } while (!isValidMove(startX, startY, endX, endY) || 
             board[startX][startY] == '.' || 
             (board[endX][endY] != '.' && board[endX][endY] < 'a'));
    printf("AI moves from %c%d to %c%d\n", startY + 'A', 8 - startX, endY + 'A', 8 - endX);
    makeMove(startX, startY, endX, endY);
}

int main() {
    srand(time(0));
    initializeBoard();
    printBoard();

    while (1) {
        printf("Enter your move (e.g., E2 to E4): ");
        char start[3], end[3];
        scanf("%s to %s", start, end);
        
        int startX = 8 - (start[1] - '0');
        int startY = start[0] - 'A';
        int endX = 8 - (end[1] - '0');
        int endY = end[0] - 'A';

        if (isValidMove(startX, startY, endX, endY) && 
            board[startX][startY] != '.' && 
            (board[endX][endY] == '.' || board[endX][endY] < 'a')) {
            makeMove(startX, startY, endX, endY);
            printBoard();
        } else {
            printf("Invalid move! Please try again.\n");
            continue;
        }

        aiMove();
        printBoard();
    }
    return 0;
}