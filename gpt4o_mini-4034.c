//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 100
#define INF 100000
#define NEG_INF -100000

typedef struct {
    int from_row;
    int from_col;
    int to_row;
    int to_col;
} Move;

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_turn;
} GameState;

void init_game(GameState *game) {
    const char initial_board[BOARD_SIZE][BOARD_SIZE] = {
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
    game->current_turn = 'w'; // white starts
}

void print_board(const GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(const GameState *game, Move move) {
    // This function should validate the move according to chess rules.
    // For simplicity, we'll not enforce any rules here.
    return true;
}

void make_move(GameState *game, Move move) {
    game->board[move.to_row][move.to_col] = game->board[move.from_row][move.from_col];
    game->board[move.from_row][move.from_col] = ' ';
    game->current_turn = (game->current_turn == 'w') ? 'b' : 'w'; // Switch turns
}

int evaluate_board(const GameState *game) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = game->board[i][j];
            if (piece == 'P') score += 1;
            else if (piece == 'N' || piece == 'B') score += 3;
            else if (piece == 'R') score += 5;
            else if (piece == 'Q') score += 9;
            else if (piece == 'K') score += 0; // king doesn't count
            else if (piece == 'p') score -= 1;
            else if (piece == 'n' || piece == 'b') score -= 3;
            else if (piece == 'r') score -= 5;
            else if (piece == 'q') score -= 9;
        }
    }
    return score;
}

int minimax(GameState *game, int depth, bool maximizing_player) {
    if (depth == 0) {
        return evaluate_board(game);
    }

    if (maximizing_player) {
        int max_eval = NEG_INF;
        // Iterate over all possible moves
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        Move move = {i, j, k, l};
                        if (is_valid_move(game, move)) {
                            GameState new_game = *game;
                            make_move(&new_game, move);
                            int eval = minimax(&new_game, depth - 1, false);
                            max_eval = (eval > max_eval) ? eval : max_eval;
                        }
                    }
                }
            }
        }
        return max_eval;
    } else { // minimizing player
        int min_eval = INF;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        Move move = {i, j, k, l};
                        if (is_valid_move(game, move)) {
                            GameState new_game = *game;
                            make_move(&new_game, move);
                            int eval = minimax(&new_game, depth - 1, true);
                            min_eval = (eval < min_eval) ? eval : min_eval;
                        }
                    }
                }
            }
        }
        return min_eval;
    }
}

Move find_best_move(GameState *game) {
    Move best_move = {0, 0, 0, 0};
    int best_value = NEG_INF;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int k = 0; k < BOARD_SIZE; k++) {
                for (int l = 0; l < BOARD_SIZE; l++) {
                    Move move = {i, j, k, l};
                    if (is_valid_move(game, move)) {
                        GameState new_game = *game;
                        make_move(&new_game, move);
                        int move_value = minimax(&new_game, 3, false);
                        if (move_value > best_value) {
                            best_value = move_value;
                            best_move = move;
                        }
                    }
                }
            }
        }
    }
    return best_move;
}

int main() {
    GameState game;
    init_game(&game);
    
    while (true) {
        print_board(&game);
        
        // AI makes a move
        if (game.current_turn == 'b') {
            Move best_move = find_best_move(&game);
            make_move(&game, best_move);
            printf("AI moved from (%d, %d) to (%d, %d)\n", best_move.from_row, best_move.from_col, best_move.to_row, best_move.to_col);
        } else {
            // Player move logic (you can implement user input functionality here)
            printf("Player's turn (white), enter your move (e.g., 0 1 2 1): \n");
            Move player_move;
            scanf("%d %d %d %d", &player_move.from_row, &player_move.from_col, &player_move.to_row, &player_move.to_col);
            if (is_valid_move(&game, player_move)) {
                make_move(&game, player_move);
            } else {
                printf("Invalid move. Try again.\n");
            }
        }
    }

    return 0;
}