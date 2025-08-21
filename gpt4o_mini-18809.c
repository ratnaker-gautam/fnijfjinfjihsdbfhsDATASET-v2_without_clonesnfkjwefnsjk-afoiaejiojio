//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for White, -1 for Black
} Game;

void initialize_board(Game *game) {
    const char *pieces = "RNBQKBNR";
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == 0) {
                game->board[i][j] = pieces[j]; // Black pieces
            } else if (i == 1) {
                game->board[i][j] = 'P'; // Black pawns
            } else if (i == 6) {
                game->board[i][j] = 'p'; // White pawns
            } else if (i == 7) {
                game->board[i][j] = pieces[j] + 32; // White pieces
            } else {
                game->board[i][j] = ' ';
            }
        }
    }
    game->turn = 1; // White goes first
}

void print_board(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    char piece = game->board[from_row][from_col];
    if (piece == ' ') return 0; // No piece to move
    if ((game->turn == 1 && piece >= 'a') || (game->turn == -1 && piece <= 'Z'))
        return 0; // Wrong turn

    // Basic move validation (to be refined)
    if (game->board[to_row][to_col] != ' ' && 
        ((game->turn == 1 && game->board[to_row][to_col] >= 'a') || 
         (game->turn == -1 && game->board[to_row][to_col] <= 'Z'))) {
        return 0; // Can't capture your own piece
    }

    return 1; // Valid for now
}

void move_piece(Game *game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = ' ';
    game->turn *= -1; // Switch turn
}

void get_user_input(Game *game, int *from_row, int *from_col, int *to_row, int *to_col) {
    char from[3], to[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", from, to);
    *from_col = from[0] - 'a';
    *from_row = 8 - (from[1] - '0');
    *to_col = to[0] - 'a';
    *to_row = 8 - (to[1] - '0');
}

int main() {
    Game game;
    initialize_board(&game);
    
    while (1) {
        print_board(&game);
        
        int from_row, from_col, to_row, to_col;
        get_user_input(&game, &from_row, &from_col, &to_row, &to_col);
        
        if (is_valid_move(&game, from_row, from_col, to_row, to_col)) {
            move_piece(&game, from_row, from_col, to_row, to_col);
        } else {
            printf("Invalid move, try again.\n");
        }
        
        // Check for checkmate/stalemate conditions can be added here
    }

    return 0;
}