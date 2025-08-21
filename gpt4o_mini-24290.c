//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} ChessGame;

void initBoard(ChessGame *game) {
    const char *initialSetup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(game->board[i], initialSetup[i], BOARD_SIZE);
    }
    game->currentPlayer = 'W'; // White moves first
}

void printBoard(ChessGame *game) {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf(" +----------------\n");
}

bool isValidCoordinate(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

bool isMoveValid(ChessGame *game, int fromX, int fromY, int toX, int toY) {
    // Basic example of validity check, to be expanded
    char piece = game->board[fromX][fromY];
    if ((piece == '.') || (piece > 'Z' && game->currentPlayer == 'W') || (piece < 'a' && game->currentPlayer == 'B')) {
        return false; // Empty square or wrong player's piece
    }
    return true; // For simplicity, we assume the rest of the conditions are fulfilled
}

void makeMove(ChessGame *game, int fromX, int fromY, int toX, int toY) {
    if (isMoveValid(game, fromX, fromY, toX, toY)) {
        game->board[toX][toY] = game->board[fromX][fromY];
        game->board[fromX][fromY] = '.';
        // Toggle player
        game->currentPlayer = (game->currentPlayer == 'W') ? 'B' : 'W';
    } else {
        printf("Error: Invalid move detected! Please try again.\n");
    }
}

void getMove(char *move) {
    printf("Enter your move (e.g., e2 e4): ");
    fgets(move, 6, stdin);
    move[strcspn(move, "\n")] = 0; // Remove newline character
}

void parseMove(char *move, int *fromX, int *fromY, int *toX, int *toY) {
    if (move[0] >= 'a' && move[0] <= 'h') fromY[0] = move[0] - 'a';
    fromX[0] = 8 - (move[1] - '0');
    if (move[3] >= 'a' && move[3] <= 'h') toY[0] = move[3] - 'a';
    toX[0] = 8 - (move[4] - '0');
}

int main() {
    ChessGame game;
    char move[6];

    initBoard(&game);

    while (true) {
        printBoard(&game);
        
        getMove(move);
        if (strcmp(move, "exit") == 0) {
            printf("Exiting game. Stay paranoid and safe!\n");
            break;
        }

        int fromX, fromY, toX, toY;
        parseMove(move, &fromX, &fromY, &toX, &toY);
        
        makeMove(&game, fromX, fromY, toX, toY);
    }

    return 0;
}