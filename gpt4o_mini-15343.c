//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

#define WHITE_PIECES "PRNBQK"
#define BLACK_PIECES "prnbqk"

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for white, -1 for black
} ChessGame;

void initializeBoard(ChessGame *game) {
    const char *initial_position[] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "        ",
        "        ",
        "        ",
        "        ",
        "pppppppp",
        "rnbqkbnr"
    };

    memset(game->board, EMPTY, sizeof(game->board));
    
    for (int i = 0; i < BOARD_SIZE; i++)
        strncpy(game->board[i], initial_position[i], BOARD_SIZE);
    
    game->turn = 1; // White starts first
}

void printBoard(ChessGame *game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int isMoveValid(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    // Basic validity checks; full rules omitted for simplicity
    char piece = game->board[startRow][startCol];

    // Ensure moves are within bounds
    if (startRow < 0 || startRow >= BOARD_SIZE || endRow < 0 || endRow >= BOARD_SIZE ||
        startCol < 0 || startCol >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;
    }

    // Validate if a player's own piece is being moved
    if (((piece >= 'A' && piece <= 'Z') && game->turn == -1) || 
        ((piece >= 'a' && piece <= 'z') && game->turn == 1)) {
        return 0;
    }

    // Example movement rules for pawns
    if (piece == PAWN) {
        int direction = (game->turn == 1) ? -1 : 1;
        if ((endCol == startCol) && (endRow == startRow + direction) && (game->board[endRow][endCol] == EMPTY)) {
            return 1; // Single square advance
        }
    }
    
    return 0;
}

void makeMove(ChessGame *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = EMPTY;
    game->turn *= -1; // Switch turn
}

int main() {
    ChessGame game;
    char input[5];
    initializeBoard(&game);
    
    while (1) {
        printBoard(&game);
        printf("Turn: %s. Enter move (e.g., e2 e4): ", game.turn == 1 ? "White" : "Black");
        
        fgets(input, sizeof(input), stdin);
        int startRow = 8 - (input[1] - '0');
        int startCol = input[0] - 'a';
        int endRow = 8 - (input[4] - '0');
        int endCol = input[3] - 'a';
        
        if (isMoveValid(&game, startRow, startCol, endRow, endCol)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}