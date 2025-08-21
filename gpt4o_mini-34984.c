//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessGame;

void initializeBoard(ChessGame *game) {
    const char *initial[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(game->board[i], initial[i]);
    }
}

void printBoard(ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j] ? game->board[i][j] : '.');
        }
        printf("\n");
    }
}

int isValidMove(ChessGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    // This function can be greatly expanded to include actual chess rules
    if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE ||
        toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
        return 0;
    }
    if (game->board[fromRow][fromCol] == ' ' || game->board[toRow][toCol] != ' ') {
        return 0; // Invalid move
    }
    return 1; // Just a basic validation
}

void makeMove(ChessGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = ' ';
}

void randomMove(ChessGame *game) {
    int fromRow, fromCol, toRow, toCol;
    do {
        fromRow = rand() % SIZE;
        fromCol = rand() % SIZE;
        toRow = rand() % SIZE;
        toCol = rand() % SIZE;
    } while(!isValidMove(game, fromRow, fromCol, toRow, toCol));
    
    makeMove(game, fromRow, fromCol, toRow, toCol);
}

int main() {
    srand(time(NULL));
    ChessGame game;
    char move[5];

    initializeBoard(&game);
    printf("Welcome to the Chess game against a simple AI!\n");

    while (1) {
        printBoard(&game);

        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        if (move[0] == '\n') break; // Exit on empty input

        // Convert input to indices
        int fromRow = move[1] - '1';
        int fromCol = move[0] - 'a';
        int toRow = move[4] - '1';
        int toCol = move[3] - 'a';

        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            randomMove(&game);
        } else {
            printf("Invalid move, try again!\n");
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}