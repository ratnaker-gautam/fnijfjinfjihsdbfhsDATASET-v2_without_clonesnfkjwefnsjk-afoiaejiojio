//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int current_player;
} GameState;

void initialize_game(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE; // White pawns
        game->board[6][i] = BLACK; // Black pawns
    }
    
    // Place other pieces
    game->board[0][0] = game->board[0][7] = WHITE; // Rooks
    game->board[0][1] = game->board[0][6] = WHITE; // Knights
    game->board[0][2] = game->board[0][5] = WHITE; // Bishops
    game->board[0][3] = WHITE; // Queen
    game->board[0][4] = WHITE; // King

    game->board[7][0] = game->board[7][7] = BLACK; // Rooks
    game->board[7][1] = game->board[7][6] = BLACK; // Knights
    game->board[7][2] = game->board[7][5] = BLACK; // Bishops
    game->board[7][3] = BLACK; // Queen
    game->board[7][4] = BLACK; // King

    game->current_player = WHITE; // Start with white
}

void print_board(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case WHITE: printf(" W "); break;
                case BLACK: printf(" B "); break;
                case EMPTY: printf(" . "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

int evaluate_board(GameState *game) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            score += game->board[i][j];
        }
    }
    return score;
}

int minimax(GameState *game, int depth, int is_maximizing) {
    if (depth == 0) {
        return evaluate_board(game);
    }

    if (is_maximizing) {
        int best_score = -10000;
        // Simple AI logic for maximizing
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (game->board[i][j] == WHITE) {
                    for (int k = 0; k < BOARD_SIZE; k++) {
                        for (int l = 0; l < BOARD_SIZE; l++) {
                            if (game->board[k][l] == EMPTY) {
                                GameState child = *game;
                                child.board[k][l] = child.board[i][j];
                                child.board[i][j] = EMPTY;
                                child.current_player = BLACK;
                                int score = minimax(&child, depth - 1, 0);
                                best_score = (score > best_score) ? score : best_score;
                            }
                        }
                    }
                }
            }
        }
        return best_score;
    } else {
        int best_score = 10000;
        // Simple AI logic for minimizing
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (game->board[i][j] == BLACK) {
                    for (int k = 0; k < BOARD_SIZE; k++) {
                        for (int l = 0; l < BOARD_SIZE; l++) {
                            if (game->board[k][l] == EMPTY) {
                                GameState child = *game;
                                child.board[k][l] = child.board[i][j];
                                child.board[i][j] = EMPTY;
                                child.current_player = WHITE;
                                int score = minimax(&child, depth - 1, 1);
                                best_score = (score < best_score) ? score : best_score;
                            }
                        }
                    }
                }
            }
        }
        return best_score;
    }
}

void ai_move(GameState *game) {
    int best_val = -10000;
    int move_from_x, move_from_y, move_to_x, move_to_y;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        if (game->board[k][l] == EMPTY) {
                            GameState child = *game;
                            child.board[k][l] = child.board[i][j];
                            child.board[i][j] = EMPTY;
                            child.current_player = BLACK;
                            int move_value = minimax(&child, 2, 0);
                            if (move_value > best_val) {
                                move_from_x = i;
                                move_from_y = j;
                                move_to_x = k;
                                move_to_y = l;
                                best_val = move_value;
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Make the best move found
    game->board[move_to_x][move_to_y] = game->board[move_from_x][move_from_y];
    game->board[move_from_x][move_from_y] = EMPTY;
    game->current_player = BLACK; // Switch to black after move
}

int main() {
    GameState game;
    initialize_game(&game);

    printf("Welcome to the Happy C Chess AI!\n");
    while (1) {
        print_board(&game);
        
        if (game.current_player == WHITE) {
            printf("It's your turn! (W - White)\n");
            int move_from_x, move_from_y, move_to_x, move_to_y;
            printf("Enter your move (from_row from_col to_row to_col): ");
            scanf("%d %d %d %d", &move_from_x, &move_from_y, &move_to_x, &move_to_y);
            game.board[move_to_x][move_to_y] = game.board[move_from_x][move_from_y];
            game.board[move_from_x][move_from_y] = EMPTY;
            game.current_player = BLACK;
        } else {
            printf("AI (B - Black) is thinking...\n");
            ai_move(&game);
        }
    }
    
    return 0;
}