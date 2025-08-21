//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define INF 10000

typedef struct {
    char board[SIZE][SIZE];
} GameState;

void initialize_board(GameState *game) {
    const char *initial_positions[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(game->board[i], initial_positions[i]);
    }
}

void print_board(const GameState *game) {
    printf("   a b c d e f g h\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d  ", SIZE - row);
        for (int col = 0; col < SIZE; col++) {
            printf("%c ", game->board[row][col] == '.' ? '.' : game->board[row][col]);
        }
        printf("\n");
    }
}

bool is_valid_move(const char piece, int from_x, int from_y, int to_x, int to_y) {
    // Simplified validation logic for examples like pawn, knight, etc.
    if (piece == 'P') return (from_x == to_x && (to_y - from_y == 1));
    if (piece == 'p') return (from_x == to_x && (from_y - to_y == 1));
    // ... Other piece moves
    return false;
}

int evaluate_board(const GameState *game) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char piece = game->board[i][j];
            if (piece == 'P') score += 1;
            else if (piece == 'p') score -= 1;
            // ... Evaluations for other pieces
        }
    }
    return score;
}

int minimax(GameState *game, int depth, bool is_maximizing) {
    int score = evaluate_board(game);
    if (depth == 0 || score >= INF || score <= -INF) return score;

    if (is_maximizing) {
        int max_eval = -INF;
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                char piece = game->board[row][col];
                if (piece == 'P') { // Example: Evaluate only a pawn for demonstration
                    // Simulate the move
                    GameState new_game = *game;
                    if (is_valid_move(piece, row, col, row + 1, col)) {
                        new_game.board[row][col] = '.';
                        new_game.board[row + 1][col] = piece;
                        max_eval = fmax(max_eval, minimax(&new_game, depth - 1, false));
                    }
                }
            }
        }
        return max_eval;
    } else {
        int min_eval = INF;
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                char piece = game->board[row][col];
                if (piece == 'p') { // Example: Evaluate only a pawn for demonstration
                    // Simulate the move
                    GameState new_game = *game;
                    if (is_valid_move(piece, row, col, row - 1, col)) {
                        new_game.board[row][col] = '.';
                        new_game.board[row - 1][col] = piece;
                        min_eval = fmin(min_eval, minimax(&new_game, depth - 1, true));
                    }
                }
            }
        }
        return min_eval;
    }
}

void make_move(GameState *game) {
    int best_move = -INF; 
    // Add move determination logic here
    for (int depth = 1; depth <= 3; depth++) {
        int current_eval = minimax(game, depth, true);
        if (current_eval > best_move) {
            best_move = current_eval;
        }
    }
    // For demonstration: placeholder for best move
    printf("AI (paranoid) thinks it's best to move... \n");
}

int main() {
    GameState game;
    initialize_board(&game);
    print_board(&game);

    while (true) {
        make_move(&game);
        print_board(&game);
        // Game loop continues, read moves from user, etc.
    }

    return 0;
}