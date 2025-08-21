//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessGame;

void initializeBoard(ChessGame *game) {
    char initialBoard[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(game->board, initialBoard, sizeof(initialBoard));
}

void printBoard(ChessGame *game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j] == ' ' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(ChessGame *game, char move[5]) {
    // Ensure the move is in the correct format (e.g., e2 to e4)
    // This function can be expanded to check if the move is legally allowed for the piece.
    if (strlen(move) != 5 || move[2] != ' ') {
        return false;
    }
    if (move[0] < 'a' || move[0] > 'h' || move[3] < 'a' || move[3] > 'h') {
        return false;
    }
    if (move[1] < '1' || move[1] > '8' || move[4] < '1' || move[4] > '8') {
        return false;
    }
    return true;
}

// Basic checker: just move pieces from one location to another
void movePiece(ChessGame *game, char move[5]) {
    int startRow = 8 - (move[1] - '0');
    int startCol = move[0] - 'a';
    int endRow = 8 - (move[4] - '0');
    int endCol = move[3] - 'a';

    if (game->board[startRow][startCol] != ' ') {
        game->board[endRow][endCol] = game->board[startRow][startCol];
        game->board[startRow][startCol] = ' ';
    }
}

void aiMove(ChessGame *game) {
    // An ultra-simple AI that just makes a random move.
    int fromRow = rand() % SIZE;
    int fromCol = rand() % SIZE;
    int toRow = rand() % SIZE;
    int toCol = rand() % SIZE;

    if (game->board[fromRow][fromCol] != ' ') {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = ' ';
        printf("AI moved from %c%d to %c%d\n", fromCol + 'a', 8 - fromRow, toCol + 'a', 8 - toRow);
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    printBoard(&game);
    
    char move[5];

    while (true) {
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove newline character
        
        if (!isValidMove(&game, move)) {
            printf("Invalid move format. Please enter again!\n");
            continue;
        }

        movePiece(&game, move);
        printBoard(&game);
        
        if (/* check for game over conditions like checkmate */ false) {
            printf("Game over!\n");
            break;
        }

        printf("AI's turn...\n");
        aiMove(&game);
        printBoard(&game);

        if (/* check for game over conditions for AI */ false) {
            printf("Game over!\n");
            break;
        }
    }
    return 0;
}