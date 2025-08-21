//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} ChessGame;

void initBoard(ChessGame *game) {
    const char *initial[] = {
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
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = initial[i][j];
        }
    }
    game->turn = WHITE; // White starts first
}

void printBoard(const ChessGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("Turn: %s\n", game->turn == WHITE ? "White" : "Black");
}

int isMoveValid(const ChessGame *game, int srcRow, int srcCol, int destRow, int destCol) {
    char piece = game->board[srcRow][srcCol];
    char target = game->board[destRow][destCol];

    if (piece == '.' || (target != '.' && (target < 'a' && piece < 'a'))) {
        return 0; // Invalid move
    }
    return 1; // Valid move
}

void makeMove(ChessGame *game, int srcRow, int srcCol, int destRow, int destCol) {
    if (isMoveValid(game, srcRow, srcCol, destRow, destCol)) {
        game->board[destRow][destCol] = game->board[srcRow][srcCol];
        game->board[srcRow][srcCol] = '.';
        game->turn *= -1; // Change turn
    } else {
        printf("Invalid move!\n");
    }
}

void freeResources(ChessGame *game) {
    // Currently no dynamic memory, but placed for code cleanliness
}

int main() {
    ChessGame game;
    initBoard(&game);
    printBoard(&game);

    while (1) {
        char move[5];
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);
        if (move[0] == 'q') break; // Quit if user enters 'q'

        int srcRow = 8 - (move[1] - '0');
        int srcCol = move[0] - 'a';
        int destRow = 8 - (move[4] - '0');
        int destCol = move[3] - 'a';

        makeMove(&game, srcRow, srcCol, destRow, destCol);
        printBoard(&game);
    }

    freeResources(&game);
    return 0;
}