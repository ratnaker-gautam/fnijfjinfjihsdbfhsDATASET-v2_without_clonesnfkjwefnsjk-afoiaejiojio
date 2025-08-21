//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define N 8

typedef struct {
    char board[N][N];
} Checkers;

void initializeBoard(Checkers *game) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j] = ' ';
            } else if (i < 3) {
                game->board[i][j] = 'b'; // black pieces
            } else if (i > 4) {
                game->board[i][j] = 'r'; // red pieces
            } else {
                game->board[i][j] = ' ';
            }
        }
    }
}

void printBoard(Checkers *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < N; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int validMove(Checkers *game, int startX, int startY, int endX, int endY) {
    int dx = endX - startX;
    int dy = endY - startY;

    if (endX < 0 || endX >= N || endY < 0 || endY >= N) return 0; // out of bounds
    if (game->board[endX][endY] != ' ') return 0; // destination occupied
    if (game->board[startX][startY] == ' ' || (startX + startY) % 2 == 0) return 0; // no piece or wrong square

    // Regular moves for red and black
    if (abs(dx) == 1 && abs(dy) == 1) return 1;
    
    // Capture moves
    if (abs(dx) == 2 && abs(dy) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        char midPiece = game->board[midX][midY];
        return (midPiece == 'r' || midPiece == 'b') && midPiece != game->board[startX][startY];
    }

    return 0;
}

void makeMove(Checkers *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = ' ';
    
    // Capture logic
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = ' '; // remove the captured piece
    }
}

int main() {
    Checkers game;
    initializeBoard(&game);
    printBoard(&game);

    char columns[] = "ABCDEFGH";
    char input[5];
    int startX, startY, endX, endY;
    
    while (1) {
        printf("Enter your move (e.g., A3 B4): ");
        if (!fgets(input, sizeof(input), stdin)) break;
        startX = atoi(&input[1]) - 1;
        startY = strchr(columns, toupper(input[0])) - columns;
        endX = atoi(&input[4]) - 1;
        endY = strchr(columns, toupper(input[3])) - columns;

        if (validMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            printBoard(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }

        // Add logic for checking for game over or turns here
    }
    
    return 0;
}