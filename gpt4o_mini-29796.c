//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char turn;
} GameState;

void initialize_board(GameState *game) {
    memset(game->board, ' ', sizeof(game->board));
    game->turn = WHITE;

    // Initial position of pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE;  // White pawns
        game->board[6][i] = BLACK;  // Black pawns
    }

    game->board[0][0] = game->board[0][7] = WHITE; // Rooks
    game->board[0][1] = game->board[0][6] = WHITE; // Knights
    game->board[0][2] = game->board[0][5] = WHITE; // Bishops
    game->board[0][3] = WHITE;                       // Queen
    game->board[0][4] = WHITE;                       // King

    game->board[7][0] = game->board[7][7] = BLACK; // Rooks
    game->board[7][1] = game->board[7][6] = BLACK; // Knights
    game->board[7][2] = game->board[7][5] = BLACK; // Bishops
    game->board[7][3] = BLACK;                       // Queen
    game->board[7][4] = BLACK;                       // King
}

void print_board(GameState *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_row, int from_col, int to_row, int to_col, GameState *game) {
    // Here we can add checks for specific piece rules in the future
    return from_row >= 0 && from_row < BOARD_SIZE && from_col >= 0 && from_col < BOARD_SIZE &&
           to_row >= 0 && to_row < BOARD_SIZE && to_col >= 0 && to_col < BOARD_SIZE &&
           game->board[from_row][from_col] != ' ' &&
           game->board[to_row][to_col] != game->board[from_row][from_col];
}

void move_piece(int from_row, int from_col, int to_row, int to_col, GameState *game) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = ' ';
    game->turn = (game->turn == WHITE) ? BLACK : WHITE; // switch turn
}

void play_game() {
    GameState game;
    initialize_board(&game);
    char input[5];
    
    while (1) {
        print_board(&game);
        printf("Turn: %c. Enter move (e.g., E2 E4): ", game.turn);
        fgets(input, sizeof(input), stdin);

        int from_col = input[0] - 'A';
        int from_row = 8 - (input[1] - '0');
        int to_col = input[3] - 'A';
        int to_row = 8 - (input[4] - '0');

        if (is_valid_move(from_row, from_col, to_row, to_col, &game)) {
            move_piece(from_row, from_col, to_row, to_col, &game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Simple Chess Engine!\n");
    play_game();
    return 0;
}