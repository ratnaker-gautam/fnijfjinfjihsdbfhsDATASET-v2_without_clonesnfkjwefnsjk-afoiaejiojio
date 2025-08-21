//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define MAX_MOVES 100
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int current_player;
} GameState;

void initialize_board(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE;    // White pawns
        game->board[6][i] = BLACK;    // Black pawns
    }
    game->current_player = WHITE;
}

void print_board(GameState *game) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE) {
                putchar('P'); // Pawn
            } else if (game->board[i][j] == BLACK) {
                putchar('p'); // Pawn
            } else {
                putchar('.'); // Empty square
            }
            putchar(' ');
        }
        printf("%d\n", 8 - i);
    }
    printf("   a b c d e f g h\n");
}

int is_valid_move(int start_row, int start_col, int end_row, int end_col, GameState *game) {
    // You may want to add more checks here (like range checking, etc.)
    if (game->current_player == WHITE && start_row == 1 && end_row == 3 && start_col == end_col && game->board[end_row][end_col] == EMPTY) {
        return 1; // Double move for white
    } else if (game->current_player == WHITE && start_row + 1 == end_row && start_col == end_col && game->board[end_row][end_col] == EMPTY) {
        return 1; // Single move for white
    } else if (game->current_player == BLACK && start_row == 6 && end_row == 4 && start_col == end_col && game->board[end_row][end_col] == EMPTY) {
        return 1; // Double move for black
    } else if (game->current_player == BLACK && start_row - 1 == end_row && start_col == end_col && game->board[end_row][end_col] == EMPTY) {
        return 1; // Single move for black
    }
    return 0; // Invalid move
}

void make_move(int start_row, int start_col, int end_row, int end_col, GameState *game) {
    game->board[end_row][end_col] = game->board[start_row][start_col];
    game->board[start_row][start_col] = EMPTY;
    game->current_player = -game->current_player; // Switch players
}

void paranoid_play(GameState *game) {
    char move[5];
    while (1) {
        printf("Current player: %s\n", game->current_player == WHITE ? "White" : "Black");
        print_board(game);
        printf("Enter your move (e.g., e2 e4): ");
        fgets(move, sizeof(move), stdin);

        int start_col = move[0] - 'a';
        int start_row = 8 - (move[1] - '0');
        int end_col = move[3] - 'a';
        int end_row = 8 - (move[4] - '0');

        if (!is_valid_move(start_row, start_col, end_row, end_col, game)) {
            printf("Invalid move! Try again...\n");
            continue;
        }
        
        make_move(start_row, start_col, end_row, end_col, game);
    }
}

int main() {
    GameState game;
    initialize_board(&game);
    printf("Welcome to the paranoid chess engine! Don't trust your moves...\n");
    paranoid_play(&game);
    return 0;
}