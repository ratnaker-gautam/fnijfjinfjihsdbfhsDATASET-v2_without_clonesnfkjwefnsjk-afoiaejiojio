//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_DEPTH 3

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for WHITE, -1 for BLACK
} GameState;

void init_game(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    // Set up white pieces
    game->board[0][0] = game->board[0][7] = WHITE; // Rooks
    game->board[0][1] = game->board[0][6] = WHITE; // Knights
    game->board[0][2] = game->board[0][5] = WHITE; // Bishops
    game->board[0][3] = WHITE; // Queen
    game->board[0][4] = WHITE; // King
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE; // Pawns
    }
    
    // Set up black pieces
    game->board[7][0] = game->board[7][7] = BLACK; // Rooks
    game->board[7][1] = game->board[7][6] = BLACK; // Knights
    game->board[7][2] = game->board[7][5] = BLACK; // Bishops
    game->board[7][3] = BLACK; // Queen
    game->board[7][4] = BLACK; // King
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[6][i] = BLACK; // Pawns
    }

    game->turn = 1; // White starts
}

void print_board(const GameState *game) {
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE) {
                printf("W ");
            } else if (game->board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int evaluate_board(const GameState *game) {
    int score = 0;
    // Simple heuristic: count pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE) score += 1;
            if (game->board[i][j] == BLACK) score -= 1;
        }
    }
    return score;
}

int minimax(GameState *game, int depth, int alpha, int beta, int maximizingPlayer) {
    if (depth == 0) {
        return evaluate_board(game);
    }

    if (maximizingPlayer) {
        int maxEval = -1000;
        // Generate your own moves here (skipping for brevity)
        // Let's assume we have a method `generate_moves` that populates possible moves
        
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                // Example move (replace with your move generator)
                if (game->board[i][j] == WHITE) {
                    game->board[i][j] = EMPTY; // Move piece (which is not the real logic here)
                    int eval = minimax(game, depth - 1, alpha, beta, 0);
                    game->board[i][j] = WHITE; // undo the move
                    
                    maxEval = (eval > maxEval) ? eval : maxEval;
                    alpha = (alpha > eval) ? alpha : eval;

                    if (beta <= alpha) {
                        break; // Beta cut-off
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 1000;
        // Generate moves for the opponent
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (game->board[i][j] == BLACK) {
                    game->board[i][j] = EMPTY; // Move piece (not real logic)
                    int eval = minimax(game, depth - 1, alpha, beta, 1);
                    game->board[i][j] = BLACK; // undo the move

                    minEval = (eval < minEval) ? eval : minEval;
                    beta = (beta < eval) ? beta : eval;

                    if (beta <= alpha) {
                        break; // Alpha cut-off
                    }
                }
            }
        }
        return minEval;
    }
}

void ai_move(GameState *game) {
    int bestEval = -1000;
    int bestMove = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE) {
                game->board[i][j] = EMPTY; // Temporarily move
                int eval = minimax(game, MAX_DEPTH, -1000, 1000, 0);
                game->board[i][j] = WHITE; // Undo move
                
                if (eval > bestEval) {
                    bestEval = eval;
                    bestMove = i * BOARD_SIZE + j; // Simple representation of the move
                }
            }
        }
    }

    printf("AI chooses move with score: %d\n", bestEval);
    // Would actually implement moving the piece based on bestMove
}

int main() {
    GameState game;
    init_game(&game);
    
    while (1) {
        print_board(&game);
        if (game.turn == 1) {
            printf("Your move (enter row and column): ");
            int row, col;
            scanf("%d %d", &row, &col);
            game.board[row][col] = WHITE;
            game.turn = -1; // Switch turn
        } else {
            ai_move(&game);
            game.turn = 1; // Switch turn back
        }
    }
    
    return 0;
}