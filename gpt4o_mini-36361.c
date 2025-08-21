//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[SIZE][SIZE];
    int turn;
} ChessGame;

void initializeGame(ChessGame* game) {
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
    memcpy(game->board, initial, sizeof(initial));
    game->turn = WHITE;
}

void printBoard(ChessGame* game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(ChessGame* game, int from_row, int from_col, int to_row, int to_col) {
    char piece = game->board[from_row][from_col];
    if (piece == ' ' || 
        (game->turn == WHITE && piece >= 'a') || 
        (game->turn == BLACK && piece <= 'Z')) {
        return 0; // Invalid move
    }
    if (game->board[to_row][to_col] != ' ' &&
        ((game->turn == WHITE && game->board[to_row][to_col] >= 'A' && game->board[to_row][to_col] <= 'Z') ||
         (game->turn == BLACK && game->board[to_row][to_col] >= 'a' && game->board[to_row][to_col] <= 'z'))) {
        return 0; // Can't capture own piece
    }
    return 1; // Move is valid for now, more checks can be added (like specific piece rules)
}

void makeMove(ChessGame* game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = ' ';
    game->turn = (game->turn == WHITE) ? BLACK : WHITE; // Switch turn
}

void parseMove(char* input, int* from_row, int* from_col, int* to_row, int* to_col) {
    *from_col = input[0] - 'a';
    *from_row = SIZE - (input[1] - '0');
    *to_col = input[2] - 'a';
    *to_row = SIZE - (input[3] - '0');
}

int main() {
    ChessGame game;
    initializeGame(&game);
    char move[5];
    
    while (1) {
        printBoard(&game);
        printf("Player %c's turn. Enter your move (e.g., e2e4): ", (game.turn == WHITE) ? 'W' : 'B');
        fgets(move, sizeof(move), stdin);
        if (strlen(move) < 5) {
            printf("Invalid input, try again.\n");
            continue;
        }
        int from_row, from_col, to_row, to_col;
        parseMove(move, &from_row, &from_col, &to_row, &to_col);
        if (isMoveValid(&game, from_row, from_col, to_row, to_col)) {
            makeMove(&game, from_row, from_col, to_row, to_col);
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    
    return 0;
}