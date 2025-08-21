//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int current_turn;  // 0 for white, 1 for black
} ChessGame;

// Function prototypes
void initialize_board(ChessGame *game);
void print_board(ChessGame *game);
bool make_move(ChessGame *game, int from_row, int from_col, int to_row, int to_col);
bool is_valid_move(ChessGame *game, int from_row, int from_col, int to_row, int to_col);
bool is_in_bounds(int row, int col);
bool check_mate(ChessGame *game);
void switch_turn(ChessGame *game);
void ai_move(ChessGame *game);

int main() {
    ChessGame game;
    initialize_board(&game);
    
    while (true) {
        print_board(&game);
        if (check_mate(&game)) {
            printf("Checkmate! Player %s wins!\n", game.current_turn == 0 ? "Black" : "White");
            break;
        }
        
        int from_row, from_col, to_row, to_col;

        if (game.current_turn == 0) { // Human's turn
            printf("Enter your move (from_row from_col to_row to_col): ");
            scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);
        } else { // AI's turn
            ai_move(&game);
            continue;
        }

        if (!make_move(&game, from_row, from_col, to_row, to_col)) {
            printf("Invalid move. Try again.\n");
        } else {
            switch_turn(&game);
        }
    }

    return 0;
}

void initialize_board(ChessGame *game) {
    const char *initial_setup[] = {
        "rnbqkbnr", "pppppppp", "        ", "        ", 
        "        ", "        ", "PPPPPPPP", "RNBQKBNR"
    };
    memcpy(game->board, initial_setup, sizeof(initial_setup));
    game->current_turn = 0; // White starts first
}

void print_board(ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int row = 0; row < BOARD_SIZE; ++row) {
        printf("%d ", row + 1);
        for (int col = 0; col < BOARD_SIZE; ++col) {
            printf("%c ", game->board[row][col] ? game->board[row][col] : '.');
        }
        printf("\n");
    }
}

bool is_in_bounds(int row, int col) {
    return (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE);
}

bool is_valid_move(ChessGame *game, int from_row, int from_col, int to_row, int to_col) {
    if (!is_in_bounds(from_row, from_col) || !is_in_bounds(to_row, to_col)) return false;
    
    char piece = game->board[from_row][from_col];
    if (piece == ' ' || ((game->current_turn == 0 && piece >= 'a') || 
                         (game->current_turn == 1 && piece <= 'Z'))) {
        return false; // No piece or wrong color
    }
    
    // Simple validation for movement, can be expanded with real chess rules
    if (from_row == to_row && from_col == to_col) return false; // No stationary moves
    
    return true; // Basic checks pass (expand with actual piece logic)
}

bool make_move(ChessGame *game, int from_row, int from_col, int to_row, int to_col) {
    if (is_valid_move(game, from_row, from_col, to_row, to_col)) {
        game->board[to_row][to_col] = game->board[from_row][from_col];
        game->board[from_row][from_col] = ' ';
        return true;
    }
    return false;
}

void switch_turn(ChessGame *game) {
    game->current_turn = 1 - game->current_turn; // Toggle between 0 and 1
}

bool check_mate(ChessGame *game) {
    // Placeholder for checkmate logic
    return false; // For now, let's assume no checkmate
}

void ai_move(ChessGame *game) {
    // Basic AI that just makes a random valid move
    int from_row, from_col, to_row, to_col;

    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;
    } while (!make_move(game, from_row, from_col, to_row, to_col));

    printf("AI moved from %d%d to %d%d\n", from_row + 1, from_col + 1, to_row + 1, to_col + 1);
}