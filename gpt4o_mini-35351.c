//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    int turn; // 1 for player 1 (white), -1 for player 2 (black)
} GameState;

void initialize_board(GameState *game) {
    const char *initial_setup[] = { "rnbqkbnr", "pppppppp", "        ", "        ",
                                      "        ", "        ", "PPPPPPPP", "RNBQKBNR" };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = initial_setup[i][j];
        }
    }
    game->turn = 1; // White starts
}

void print_board(GameState *game) {
    printf("   a b c d e f g h\n");
    printf("  +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d |", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c", game->board[i][j] ? game->board[i][j] : '.');
        }
        printf(" |\n");
    }
    printf("  +----------------+\n");
}

int evaluate_board(GameState *game) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char piece = game->board[i][j];
            if (piece >= 'A' && piece <= 'Z') {
                score += piece - 'A' + 1; // Weight for white pieces
            } else if (piece >= 'a' && piece <= 'z') {
                score -= piece - 'a' + 1; // Weight for black pieces
            }
        }
    }
    return score;
}

int is_move_valid(GameState *game, int sx, int sy, int dx, int dy) {
    // Basic move validation. More rules (like checking piece type, etc.) can be added.
    if (dx < 0 || dx >= SIZE || dy < 0 || dy >= SIZE) return 0; // Out of bounds
    if (game->board[dx][dy] && (game->board[dx][dy] >= 'A') == (game->board[sx][sy] >= 'A')) return 0; // Can't capture own piece
    return 1;
}

void make_move(GameState *game, int sx, int sy, int dx, int dy) {
    game->board[dx][dy] = game->board[sx][sy]; 
    game->board[sx][sy] = ' ';
    game->turn *= -1; // Switch turn
}

int minimax(GameState *game, int depth, int alpha, int beta, int maximizingPlayer) {
    if (depth == 0) return evaluate_board(game);

    if (maximizingPlayer) {
        int maxEval = -10000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if ((game->board[x][y] >= 'A' && game->board[x][y] <= 'Z')) {
                    for (int dx = 0; dx < SIZE; dx++) {
                        for (int dy = 0; dy < SIZE; dy++) {
                            if (is_move_valid(game, x, y, dx, dy)) {
                                GameState new_game = *game;
                                make_move(&new_game, x, y, dx, dy);
                                int eval = minimax(&new_game, depth - 1, alpha, beta, 0);
                                maxEval = (eval > maxEval) ? eval : maxEval;
                                alpha = (alpha > maxEval) ? alpha : maxEval;
                                if (beta <= alpha) break;
                            }
                        }
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 10000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if ((game->board[x][y] >= 'a' && game->board[x][y] <= 'z')) {
                    for (int dx = 0; dx < SIZE; dx++) {
                        for (int dy = 0; dy < SIZE; dy++) {
                            if (is_move_valid(game, x, y, dx, dy)) {
                                GameState new_game = *game;
                                make_move(&new_game, x, y, dx, dy);
                                int eval = minimax(&new_game, depth - 1, alpha, beta, 1);
                                minEval = (eval < minEval) ? eval : minEval;
                                beta = (beta < minEval) ? beta : minEval;
                                if (beta <= alpha) break;
                            }
                        }
                    }
                }
            }
        }
        return minEval;
    }
}

void ai_move(GameState *game) {
    int bestScore = -10000;
    int bestX = -1, bestY = -1, bestDX = -1, bestDY = -1;
    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if ((game->board[x][y] >= 'A' && game->board[x][y] <= 'Z')) {
                for (int dx = 0; dx < SIZE; dx++) {
                    for (int dy = 0; dy < SIZE; dy++) {
                        if (is_move_valid(game, x, y, dx, dy)) {
                            GameState new_game = *game;
                            make_move(&new_game, x, y, dx, dy);
                            int score = minimax(&new_game, 3, -10000, 10000, 0);
                            if (score > bestScore) {
                                bestScore = score;
                                bestX = x;
                                bestY = y;
                                bestDX = dx;
                                bestDY = dy;
                            }
                        }
                    }
                }
            }
        }
    }
    make_move(game, bestX, bestY, bestDX, bestDY);
}

void player_move(GameState *game) {
    char move[5];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s", move);
    int sx = 8 - (move[1] - '0');
    int sy = move[0] - 'a';
    int dx = 8 - (move[4] - '0');
    int dy = move[3] - 'a';

    if (is_move_valid(game, sx, sy, dx, dy)) {
        make_move(game, sx, sy, dx, dy);
    } else {
        printf("Invalid move. Try again.\n");
        player_move(game);
    }
}

int main() {
    GameState game;
    initialize_board(&game);

    while (1) {
        print_board(&game);
        if (game.turn == 1) {
            player_move(&game);
        } else {
            ai_move(&game);
        }
    }

    return 0;
}