//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

void initializeBoard(char board[SIZE][SIZE]) {
    const char *initialSetup[SIZE] = {
        "rnbqkbnr", // Black pieces
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP", // White pieces
        "RNBQKBNR"
    };

    for (int i = 0; i < SIZE; i++) {
        strncpy(board[i], initialSetup[i], SIZE);
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n  a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] == ' ' ? '.' : board[i][j]);
        }
        printf("|\n");
    }
    printf(" +-----------------+\n\n");
}

int isValidMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0; // Out of bounds
    if (startX == endX && startY == endY) return 0; // No move

    char piece = board[startX][startY];
    char target = board[endX][endY];

    if (piece == ' ') return 0; // No piece to move

    int isWhite = (piece >= 'A' && piece <= 'Z');
    int isTargetEmpty = (target == ' ');

    if (isTargetEmpty || (isWhite != (target >= 'A' && target <= 'Z'))) {
        return 1; // Valid move; either empty or captures opponent's piece
    }
    
    return 0; // Invalid move
}

void makeMove(char board[SIZE][SIZE], int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = ' ';
}

void parseMove(char move[5], int *startX, int *startY, int *endX, int *endY) {
    *startY = move[0] - 'a'; // Convert character column to index
    *startX = SIZE - (move[1] - '0'); // Convert character row to index
    *endY = move[2] - 'a';
    *endX = SIZE - (move[3] - '0');
}

int main() {
    char board[SIZE][SIZE];
    char move[5];
    int startX, startY, endX, endY;

    initializeBoard(board);
    printf("Welcome to Mind-Bending Chess!\n");
    printBoard(board);

    while (1) {
        printf("Enter your move (e.g., e2e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);

        if (strncmp(move, "exit", 4) == 0) {
            break;
        }
        
        if (strlen(move) < 5) {
            printf("Invalid move format! Try again.\n");
            continue;
        }

        parseMove(move, &startX, &startY, &endX, &endY);

        if (isValidMove(board, startX, startY, endX, endY)) {
            makeMove(board, startX, startY, endX, endY);
            printBoard(board);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Exiting the Mind-Bending Chess. Thanks for playing!\n");
    return 0;
}