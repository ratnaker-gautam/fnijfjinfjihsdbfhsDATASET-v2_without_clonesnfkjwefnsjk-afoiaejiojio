//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} GameState;

void initialize_game(GameState *game) {
    char initial_board[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(game->board, initial_board, sizeof(initial_board));
    game->current_player = 'w'; // White starts
}

void print_board(GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j] == ' ' ? '.' : game->board[i][j]);
        }
        printf("\n");
    }
    printf("Current player: %c\n", game->current_player);
}

bool is_valid_move(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    // This is a simplified function stub for move validation.
    // You may need complete rules depending on piece type, etc.
    // For demonstration purposes, just check bounds and that it's moving to a different cell.
    if (start_row < 0 || start_row >= BOARD_SIZE || start_col < 0 || start_col >= BOARD_SIZE ||
        end_row < 0 || end_row >= BOARD_SIZE || end_col < 0 || end_col >= BOARD_SIZE) {
        return false;
    }
    if (start_row == end_row && start_col == end_col) {
        return false;
    }
    return true; // placeholder for actual piece validation.
}

void make_move(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    if (is_valid_move(game, start_row, start_col, end_row, end_col)) {
        game->board[end_row][end_col] = game->board[start_row][start_col];
        game->board[start_row][start_col] = ' ';
        game->current_player = (game->current_player == 'w') ? 'b' : 'w'; // toggle players
    } else {
        printf("Invalid move!\n");
    }
}

void parse_user_input(char *input, int *start_row, int *start_col, int *end_row, int *end_col) {
    // Expecting input format: 'a2 a3' for chess moves
    if (strlen(input) == 5 && input[2] == ' ') {
        *start_col = input[0] - 'a';
        *start_row = BOARD_SIZE - (input[1] - '0');
        *end_col = input[3] - 'a';
        *end_row = BOARD_SIZE - (input[4] - '0');
    }
}

int main() {
    GameState game;
    initialize_game(&game);
    print_board(&game);
    
    char input[6];
    while (true) {
        printf("Enter your move (e.g., a2 a3): ");
        fgets(input, sizeof(input), stdin);
        
        int start_row, start_col, end_row, end_col;
        parse_user_input(input, &start_row, &start_col, &end_row, &end_col);
        
        make_move(&game, start_row, start_col, end_row, end_col);
        print_board(&game);
    }

    return 0;
}