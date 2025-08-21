//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentTurn;
} Game;

void initializeBoard(Game *game) {
    const char *initialPosition[BOARD_SIZE] = {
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
        strcpy(game->board[i], initialPosition[i]);
    }
    game->currentTurn = 'W'; // White starts first
}

void printBoard(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j] == '.' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(char *move) {
    return (strlen(move) == 5 &&
            move[0] >= 'a' && move[0] <= 'h' && 
            move[1] >= '1' && move[1] <= '8' &&
            move[3] >= 'a' && move[3] <= 'h' && 
            move[4] >= '1' && move[4] <= '8');
}

void makeMove(Game *game, char *move) {
    int startRow = 8 - (move[1] - '0');
    int startCol = move[0] - 'a';
    int endRow = 8 - (move[4] - '0');
    int endCol = move[3] - 'a';

    char piece = game->board[startRow][startCol];
    game->board[endRow][endCol] = piece;
    game->board[startRow][startCol] = '.';

    game->currentTurn = (game->currentTurn == 'W') ? 'B' : 'W';
}

int main() {
    Game game;
    char move[MAX_MOVES];

    initializeBoard(&game);

    while (1) {
        printBoard(&game);
        printf("Current turn: %c\n", game.currentTurn);
        printf("Enter your move (e.g. e2 e4): ");
        fgets(move, MAX_MOVES, stdin);
        
        if (move[0] == 'q') {
            printf("Quitting the game.\n");
            break;
        }

        if (isValidMove(move)) {
            makeMove(&game, move);
        } else {
            printf("Invalid move. Correct format: <from> <to> (e.g., e2 e4)\n");
        }
    }
    return 0;
}