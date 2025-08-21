//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char current_player;
} ChessGame;

void initialize_board(ChessGame *game) {
    char initial_board[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
    };
    memcpy(game->board, initial_board, sizeof(initial_board));
    game->current_player = 'W';
}

void print_board(ChessGame *game) {
    printf("   a b c d e f g h\n");
    printf("  +----------------+\n");
    for (int row = SIZE - 1; row >= 0; row--) {
        printf("%d |", row + 1);
        for (int col = 0; col < SIZE; col++) {
            printf(" %c", game->board[row][col]);
        }
        printf(" |\n");
    }
    printf("  +----------------+\n");
}

bool is_valid_move(int start_row, int start_col, int end_row, int end_col, ChessGame *game) {
    char piece = game->board[start_row][start_col];
    
    if (piece == ' ') return false;
    
    if (piece == 'P') {
        return start_col == end_col && start_row + 1 == end_row && game->board[end_row][end_col] == ' ';
    }
    
    // Add more pieces movement logic here
    return false; // Temporary return for all other pieces
}

void make_move(int start_row, int start_col, int end_row, int end_col, ChessGame *game) {
    char piece = game->board[start_row][start_col];
    game->board[end_row][end_col] = piece;
    game->board[start_row][start_col] = ' ';
}

bool is_game_over(ChessGame *game) {
    // Simplistic check for game over - implement checks for checkmate or stalemate as needed
    return false;
}

void switch_player(ChessGame *game) {
    game->current_player = (game->current_player == 'W') ? 'B' : 'W';
}

int column_to_index(char column) {
    return column - 'a';
}

int main() {
    ChessGame game;
    initialize_board(&game);
    
    while (true) {
        print_board(&game);
        if (is_game_over(&game)) {
            printf("Game Over!\n");
            break;
        }
        
        int start_row, start_col, end_row, end_col;
        char start_col_char, end_col_char;
        
        printf("Current Player: %c\n", game.current_player);
        printf("Enter your move (e.g., e2 e4): ");
        scanf(" %c%d %c%d", &start_col_char, &start_row, &end_col_char, &end_row);
        
        start_col = column_to_index(start_col_char);
        end_col = column_to_index(end_col_char);
        start_row = start_row - 1; // Adjust for array index

        // Check for valid moves
        if (is_valid_move(start_row, start_col, end_row - 1, end_col, &game)) {
            make_move(start_row, start_col, end_row - 1, end_col, &game);
            switch_player(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}