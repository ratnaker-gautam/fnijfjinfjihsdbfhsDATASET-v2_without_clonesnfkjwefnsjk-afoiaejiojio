//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} GameState;

void init_board(GameState *state) {
    memset(state->board, EMPTY, sizeof(state->board));
    // Initialize pieces for each player
    // Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        state->board[1][i] = WHITE;
        state->board[6][i] = BLACK;
    }
    // Rooks
    state->board[0][0] = state->board[0][7] = WHITE;
    state->board[7][0] = state->board[7][7] = BLACK;
    // Knights
    state->board[0][1] = state->board[0][6] = WHITE;
    state->board[7][1] = state->board[7][6] = BLACK;
    // Bishops
    state->board[0][2] = state->board[0][5] = WHITE;
    state->board[7][2] = state->board[7][5] = BLACK;
    // Queens
    state->board[0][3] = WHITE;
    state->board[7][3] = BLACK;
    // Kings
    state->board[0][4] = WHITE;
    state->board[7][4] = BLACK;

    state->turn = WHITE;
}

void print_board(GameState *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == WHITE) {
                printf("W ");
            } else if (state->board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

bool is_valid_move(int x1, int y1, int x2, int y2, GameState *state) {
    // Check if the move is within bounds and if it's the player's turn
    if (x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) return false;
    
    int piece = state->board[x1][y1];
    if (piece != state->turn) return false; // Not the player's piece
    
    return true; // Further validation can be added based on piece type
}

void make_move(int x1, int y1, int x2, int y2, GameState *state) {
    if (is_valid_move(x1, y1, x2, y2, state)) {
        state->board[x2][y2] = state->board[x1][y1];
        state->board[x1][y1] = EMPTY;
        state->turn *= -1; // Switch turn
    } else {
        printf("Invalid move!\n");
    }
}

int minimax(GameState *state, int depth, bool isMaximizing) {
    // Base conditions and evaluation could be added here.
    // Just a placeholder logic for depth control
    if (depth == 0) return 0;

    int bestScore = isMaximizing ? -1000 : 1000;
    
    // Here we would loop through possible moves and generate new game states
    // This example does not implement that detail, but you would typically do so.

    return bestScore;
}

void ai_move(GameState *state) {
    int bestScore = -1000;
    int bestMove[4]; // best move coordinates x1, y1 -> x2, y2

    // Loop through all possible moves for the AI to find the best move
    // Placeholders for AI moves, you would implement real logic here
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == state->turn) {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (is_valid_move(i, j, x, y, state)) {
                            GameState new_state = *state;
                            make_move(i, j, x, y, &new_state);
                            int score = minimax(&new_state, 3, false);
                            if (score > bestScore) {
                                bestScore = score;
                                bestMove[0] = i;
                                bestMove[1] = j;
                                bestMove[2] = x;
                                bestMove[3] = y;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bestScore > -1000) {
        make_move(bestMove[0], bestMove[1], bestMove[2], bestMove[3], state);
        printf("AI moved from [%d, %d] to [%d, %d]\n", bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
    }
}

int main() {
    GameState state;
    init_board(&state);
    
    while (true) {
        print_board(&state);
        if (state.turn == WHITE) {
            int x1, y1, x2, y2;
            printf("Enter move (x1 y1 x2 y2): ");
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            make_move(x1, y1, x2, y2, &state);
        } else {
            ai_move(&state);
        }
    }

    return 0;
}