//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY '.'

void initializeBoard(char board[SIZE][SIZE]) {
    const char *pieces = "rnbqkbnr";
    for (int i = 0; i < SIZE; i++) {
        board[0][i] = pieces[i];
        board[1][i] = 'p';
        board[6][i] = 'P';
        board[7][i] = pieces[i] - ('a' - 'A');
        for (int j = 2; j < 6; j++) {
            board[j][i] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    // Add simple validations for movement (improved logic can be added later)
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0; // Out of bounds
    if (board[startX][startY] == EMPTY) return 0; // No piece to move
    if (board[endX][endY] != EMPTY && ((board[startX][startY] < 'a' && board[endX][endY] < 'a') || 
                                        (board[startX][startY] > 'a' && board[endX][endY] > 'a'))) {
        return 0; // Cannot capture own pieces
    }
    
    // Simplistic piece movement logic
    if (board[startX][startY] == 'p') {
        if (startY == endY && endX == startX + 1 && board[endX][endY] == EMPTY) return 1; // Normal move
        if (startY == endY && startX == 1 && endX == startX + 2 && board[endX][endY] == EMPTY) return 1; // Double move
        if (endX == startX + 1 && (endY == startY - 1 || endY == startY + 1) && board[endX][endY] != EMPTY) return 1; // Capture
    }
    // More rules will go here for other pieces like Rook, Knight, etc.
    
    return 0;
}

void makeMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    
    char input[6]; // Composed as "e2 e4"
    int startX, startY, endX, endY;

    while (1) {
        printBoard(board);
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        if (strlen(input) < 5) {
            printf("Invalid input. Please try again.\n");
            continue;
        }
        
        // Convert chess notation to array indices
        startY = input[0] - 'a'; // Convert column from 'a'-'h' to 0-7
        startX = SIZE - (input[1] - '0') - 1; // Convert row from '1'-'8' to 0-7
        endY = input[3] - 'a';
        endX = SIZE - (input[4] - '0') - 1;

        if (isValidMove(board, startX, startY, endX, endY)) {
            makeMove(board, startX, startY, endX, endY);
        } else {
            printf("Invalid move, please try again.\n");
        }
    }

    return 0;
}