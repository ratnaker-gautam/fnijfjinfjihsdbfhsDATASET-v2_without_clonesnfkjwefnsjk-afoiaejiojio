//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} ChessGame;

void initializeBoard(ChessGame *game) {
    const char *initialPosition[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    memcpy(game->board, initialPosition, sizeof(game->board));
    game->currentPlayer = 'W';
}

void printBoard(ChessGame *game) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = game->board[i][j];
            printf("%c ", piece == ' ' ? '.' : piece);
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}

int isMoveValid(ChessGame *game, int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Move is outside the board
    }

    char piece = game->board[startX][startY];
    if ((game->currentPlayer == 'W' && piece >= 'a') || 
        (game->currentPlayer == 'B' && piece <= 'Z')) {
        return 0; // Moving the opponent's piece
    }

    // Simple validation: allowing moves to empty squares or capturing
    char targetPiece = game->board[endX][endY];
    if (targetPiece != ' ' && 
        ((game->currentPlayer == 'W' && targetPiece >= 'a') || 
        (game->currentPlayer == 'B' && targetPiece <= 'Z'))) {
        return 0; // Cannot capture own piece
    }

    return 1; // Move is valid
}

void makeMove(ChessGame *game, int startX, int startY, int endX, int endY) {
    if (isMoveValid(game, startX, startY, endX, endY)) {
        game->board[endX][endY] = game->board[startX][startY];
        game->board[startX][startY] = ' ';
        game->currentPlayer = (game->currentPlayer == 'W') ? 'B' : 'W';
    } else {
        printf("Invalid move!\n");
    }
}

void getUserInput(ChessGame *game) {
    char input[5];
    int startX, startY, endX, endY;

    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, sizeof(input), stdin);
    if (sscanf(input, "%c%d %c%d", &input[0], &startY, &input[2], &endY) == 4) {
        startX = 8 - startY;
        endX = 8 - endY;
        startY = input[0] - 'a';
        endY = input[2] - 'a';

        makeMove(game, startX, startY, endX, endY);
    } else {
        printf("Invalid input format.\n");
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    
    while (1) {
        printBoard(&game);
        getUserInput(&game);
    }
    
    return 0;
}