//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} GameState;

void init_board(GameState *game) {
    const char *initial_board[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR",
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(game->board[i], initial_board[i]);
    }
    game->current_player = 'w';
}

void print_board(const GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("Current player: %c\n", game->current_player);
}

bool is_move_valid(GameState *game, int from_row, int from_col, int to_row, int to_col) {
    char piece = game->board[from_row][from_col];
    if (piece == '.') return false;  // No piece to move

    // Basic rules for movement (not comprehensive)
    if (game->current_player == 'w' && piece >= 'a') return false; // Cannot move opponent's piece
    if (game->current_player == 'b' && piece <= 'Z') return false; // Cannot move opponent's piece

    // Very simplistic move validation: just checks if the destination is empty
    if (game->board[to_row][to_col] != '.') {
        // Additional checks should be made for actual moves
        return false;
    }

    return true;
}

void make_move(GameState *game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = '.';
    game->current_player = (game->current_player == 'w') ? 'b' : 'w';
}

int piece_value(char piece) {
    switch (piece) {
        case 'p': return 1; 
        case 'P': return -1; 
        case 'r': return 5; 
        case 'R': return -5; 
        case 'n': return 3; 
        case 'N': return -3; 
        case 'b': return 3; 
        case 'B': return -3; 
        case 'q': return 9; 
        case 'Q': return -9; 
        case 'k': return 0; 
        case 'K': return 0; 
        default: return 0; 
    }
}

int evaluate_board(GameState *game) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            score += piece_value(game->board[i][j]);
        }
    }
    return score;
}

void simple_ai_move(GameState *game) {
    int best_value = -99;
    int best_move[4] = {-1, -1, -1, -1};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int x = 0; x < BOARD_SIZE; x++) {
                for (int y = 0; y < BOARD_SIZE; y++) {
                    if (is_move_valid(game, i, j, x, y)) {
                        GameState new_game = *game;
                        make_move(&new_game, i, j, x, y);
                        int move_value = evaluate_board(&new_game);
                        if (move_value > best_value) {
                            best_value = move_value;
                            best_move[0] = i; 
                            best_move[1] = j; 
                            best_move[2] = x; 
                            best_move[3] = y; 
                        }
                    }
                }
            }
        }
    }

    if (best_move[0] != -1) {
        make_move(game, best_move[0], best_move[1], best_move[2], best_move[3]);
    }
}

int main() {
    GameState game;
    init_board(&game);
    
    while (true) {
        print_board(&game);
        if (game.current_player == 'w') {
            printf("Enter your move (e.g. e2 e4): ");
            char from[3], to[3];
            scanf("%s %s", from, to);
            
            int from_row = 8 - (from[1] - '0');
            int from_col = from[0] - 'a';
            int to_row = 8 - (to[1] - '0');
            int to_col = to[0] - 'a';
            if (is_move_valid(&game, from_row, from_col, to_row, to_col)) {
                make_move(&game, from_row, from_col, to_row, to_col);
            } else {
                printf("Invalid move. Try again.\n");
            }
        } else {
            printf("AI is thinking...\n");
            simple_ai_move(&game);
        }
    }
    
    return 0;
}