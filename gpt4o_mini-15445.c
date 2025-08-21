//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE] = {
    {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(char *move) {
    // Ensure the move is exactly 5 characters: start and end positions
    if (strlen(move) != 5 || move[2] != ' ' || move[0] < 'a' || move[0] > 'h' ||
        move[3] < 'a' || move[3] > 'h' || move[1] < '1' || move[1] > '8' ||
        move[4] < '1' || move[4] > '8') {
        return 0;  // Not a valid move
    }
    return 1;  // Move is valid in format
}

void movePiece(char *move) {
    int srcRow = BOARD_SIZE - (move[1] - '0');
    int srcCol = move[0] - 'a';
    int destRow = BOARD_SIZE - (move[4] - '0');
    int destCol = move[3] - 'a';

    // Check if the source square has a piece
    if (board[srcRow][srcCol] == ' ') {
        printf("There's no piece at the starting position!\n");
        return;
    }

    // Moving the piece
    board[destRow][destCol] = board[srcRow][srcCol];
    board[srcRow][srcCol] = ' ';  // Empty the source position
    printf("Moved: %s\n", move);
}

int main() {
    char move[6]; // to store moves (e.g., "e2 e4")
    printf("Welcome to the C Chess Engine!\n");
    printf("Use standard chess notation to make moves (e.g. e2 e4)\n");
    printf("Type 'exit' to quit the game.\n\n");

    while (1) {
        printBoard();
        printf("Enter your move: ");
        fgets(move, sizeof(move), stdin);

        // Remove newline character from input
        move[strcspn(move, "\n")] = 0;

        if (strcmp(move, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        }

        if (isMoveValid(move)) {
            movePiece(move);
        } else {
            printf("Invalid move format. Please try again.\n");
        }
    }

    return 0;
}