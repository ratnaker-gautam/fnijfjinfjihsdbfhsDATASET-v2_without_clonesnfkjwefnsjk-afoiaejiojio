//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY ' '
#define SIZE 8

void initializeBoard(char board[SIZE][SIZE]) {
    const char initialBoard[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    memcpy(board, initialBoard, sizeof(initialBoard));
}

void printBoard(const char board[SIZE][SIZE]) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    // Only a placeholder for the sake of simplicity.
    // This function should contain proper move validation based on chess rules.
    return (endX >= 0 && endX < SIZE && endY >= 0 && endY < SIZE &&
             (board[endX][endY] == EMPTY || board[endX][endY] != board[startX][startY]));
}

void makeMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void simpleAI(char board[SIZE][SIZE], int *startX, int *startY, int *endX, int *endY) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] >= 'A' && board[i][j] <= 'Z') {  // Only consider AI pieces
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isMoveValid(board, i, j, x, y)) {
                            *startX = i;
                            *startY = j;
                            *endX = x;
                            *endY = y;
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    
    int startX, startY, endX, endY;
    
    while (1) {
        printBoard(board);
        
        printf("Your turn! Enter your move (e.g., e2 e4): ");
        char start[3], end[3];
        scanf("%s %s", start, end);
        
        int x1 = SIZE - (start[1] - '0');
        int y1 = start[0] - 'a';
        int x2 = SIZE - (end[1] - '0');
        int y2 = end[0] - 'a';
        
        if (isMoveValid(board, x1, y1, x2, y2)) {
            makeMove(board, x1, y1, x2, y2);
        } else {
            printf("Invalid move! Please try again.\n");
            continue;
        }
        
        simpleAI(board, &startX, &startY, &endX, &endY);
        makeMove(board, startX, startY, endX, endY);
        printf("AI moved from (%d, %d) to (%d, %d)\n", startX + 1, startY + 1, endX + 1, endY + 1);
    }

    return 0;
}