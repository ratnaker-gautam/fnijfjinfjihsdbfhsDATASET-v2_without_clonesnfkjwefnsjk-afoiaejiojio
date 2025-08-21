//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '

void initializeBoard(char board[SIZE][SIZE]) {
    // Initialize chess pieces
    char initial[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(board, initial, sizeof(initial));
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

int isValidPosition(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void movePiece(char board[SIZE][SIZE], const char* move, char player) {
    int fromX, fromY, toX, toY;
    fromX = SIZE - (move[1] - '0');
    fromY = move[0] - 'A';
    toX = SIZE - (move[4] - '0');
    toY = move[3] - 'A';

    if (isValidPosition(fromX, fromY) && isValidPosition(toX, toY) && board[fromX][fromY] != EMPTY) {
        board[toX][toY] = board[fromX][fromY];
        board[fromX][fromY] = EMPTY;
    }
}

int main() {
    char board[SIZE][SIZE];
    char player = 'W'; // Starting player
    char move[6];

    initializeBoard(board);

    while (1) {
        printBoard(board);
        printf("Player %c, enter your move (e.g. E2 E4): ", player);
        fgets(move, sizeof(move), stdin);
        if (strcmp(move, "exit\n") == 0) {
            break; // Exit the game
        }
        movePiece(board, move, player);

        // Alternate between players
        player = (player == 'W') ? 'B' : 'W';
    }

    printf("Thank you for playing!\n");
    return 0;
}