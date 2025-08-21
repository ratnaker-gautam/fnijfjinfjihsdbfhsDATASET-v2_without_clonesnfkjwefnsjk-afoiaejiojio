//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1
#define EMPTY '.'

// Piece representation
typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} GameState;

// Function to initialize the game
void init_game(GameState *game) {
    const char *initial_board[BOARD_SIZE] = {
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
        strcpy(game->board[i], initial_board[i]);
    }
    game->turn = WHITE;
}

// Function to print the current state of the board
void print_board(GameState *game) {
    printf("  a b c d e f g h\n");
    printf("  -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("  -----------------\n");
}

// Function to switch turns
void switch_turn(GameState *game) {
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

// Simple move implementation
int make_move(GameState *game, char *move) {
    int from_row = 8 - (move[1] - '0');
    int from_col = move[0] - 'a';
    int to_row = 8 - (move[4] - '0');
    int to_col = move[3] - 'a';

    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return -1; // Invalid move
    }

    char piece = game->board[from_row][from_col];
    if (piece == EMPTY || (game->turn == WHITE && piece >= 'a') || (game->turn == BLACK && piece <= 'Z')) {
        return -1; // Invalid move (either empty space or wrong turn)
    }

    game->board[to_row][to_col] = piece;
    game->board[from_row][from_col] = EMPTY;

    return 0; // Move was successful
}

// Main game loop
void play_game() {
    GameState game;
    init_game(&game);
    char move[6];

    printf("Welcome to Simple C Chess Engine!\n");
    while (1) {
        print_board(&game);
        printf("Player %s, enter your move (e.g., e2 e4): ", game.turn == WHITE ? "White" : "Black");
        if (!fgets(move, sizeof(move), stdin)) {
            break; // Handles EOF
        }
        if (make_move(&game, move) == 0) {
            switch_turn(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

// Entry point
int main() {
    play_game();
    return 0;
}