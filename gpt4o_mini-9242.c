//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} GameState;

void initialize_board(GameState *game_state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game_state->board[i][j] = EMPTY;
        }
    }
    game_state->board[0][0] = game_state->board[0][7] = WHITE; // Rooks
    game_state->board[0][1] = game_state->board[0][6] = WHITE; // Knights
    game_state->board[0][2] = game_state->board[0][5] = WHITE; // Bishops
    game_state->board[0][3] = WHITE; // Queen
    game_state->board[0][4] = WHITE; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        game_state->board[1][j] = WHITE; // White Pawns
    }

    game_state->board[7][0] = game_state->board[7][7] = BLACK; // Rooks
    game_state->board[7][1] = game_state->board[7][6] = BLACK; // Knights
    game_state->board[7][2] = game_state->board[7][5] = BLACK; // Bishops
    game_state->board[7][3] = BLACK; // Queen
    game_state->board[7][4] = BLACK; // King
    for (int j = 0; j < BOARD_SIZE; j++) {
        game_state->board[6][j] = BLACK; // Black Pawns
    }

    game_state->current_player = WHITE;
}

void print_board(const GameState *game_state) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game_state->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(GameState *game_state, int src_x, int src_y, int dest_x, int dest_y) {
    if (src_x < 0 || src_x >= BOARD_SIZE || src_y < 0 || src_y >= BOARD_SIZE ||
        dest_x < 0 || dest_x >= BOARD_SIZE || dest_y < 0 || dest_y >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (game_state->board[src_x][src_y] == EMPTY) {
        return 0; // No piece to move
    }
    if (game_state->board[src_x][src_y] == game_state->board[dest_x][dest_y]) {
        return 0; // Cannot capture own piece
    }
    
    // Simple move validation (can move to any empty space for now)
    return 1;
}

void make_move(GameState *game_state, int src_x, int src_y, int dest_x, int dest_y) {
    if (is_valid_move(game_state, src_x, src_y, dest_x, dest_y)) {
        game_state->board[dest_x][dest_y] = game_state->board[src_x][src_y];
        game_state->board[src_x][src_y] = EMPTY;
        game_state->current_player = (game_state->current_player == WHITE) ? BLACK : WHITE;
    }
}

void ai_move(GameState *game_state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game_state->board[i][j] == BLACK) { // A simple AI for black that makes a legal move if possible
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (is_valid_move(game_state, i, j, x, y)) {
                            make_move(game_state, i, j, x, y);
                            return;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    GameState game_state;
    initialize_board(&game_state);
    while (1) {
        print_board(&game_state);
        if (game_state.current_player == WHITE) {
            char src_col, dest_col;
            int src_row, dest_row;
            printf("Enter move (e.g., e2 e4): ");
            scanf(" %c%d %c%d", &src_col, &src_row, &dest_col, &dest_row);
            int src_x = BOARD_SIZE - src_row;
            int src_y = src_col - 'a';
            int dest_x = BOARD_SIZE - dest_row;
            int dest_y = dest_col - 'a';
            make_move(&game_state, src_x, src_y, dest_x, dest_y);
        } else {
            printf("AI's turn...\n");
            ai_move(&game_state);
        }
    }
    return 0;
}