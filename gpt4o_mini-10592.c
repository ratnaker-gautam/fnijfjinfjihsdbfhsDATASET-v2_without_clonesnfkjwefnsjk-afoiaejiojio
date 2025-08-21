//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int current_player;
} GameState;

void initialize_board(GameState *state) {
    memset(state->board, EMPTY, sizeof(state->board));
    // Initialize pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        state->board[1][i] = WHITE;    // White pawns
        state->board[6][i] = BLACK;    // Black pawns
    }
    // Initialize other pieces
    state->board[0][0] = state->board[0][7] = WHITE; // White rooks
    state->board[0][1] = state->board[0][6] = WHITE; // White knights
    state->board[0][2] = state->board[0][5] = WHITE; // White bishops
    state->board[0][3] = WHITE;                       // White queen
    state->board[0][4] = WHITE;                       // White king
    
    state->board[7][0] = state->board[7][7] = BLACK; // Black rooks
    state->board[7][1] = state->board[7][6] = BLACK; // Black knights
    state->board[7][2] = state->board[7][5] = BLACK; // Black bishops
    state->board[7][3] = BLACK;                       // Black queen
    state->board[7][4] = BLACK;                       // Black king

    state->current_player = WHITE;
}

void print_board(GameState *state) {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d|", 8-row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            char piece = '.';
            if (state->board[row][col] == WHITE) piece = 'P';
            if (state->board[row][col] == BLACK) piece = 'p';
            printf(" %c", piece);
        }
        printf("|\n");
    }
    printf(" +----------------\n");
}

bool move_piece(GameState *state, int src_row, int src_col, int dst_row, int dst_col) {
    if (src_row < 0 || src_row >= BOARD_SIZE || src_col < 0 || src_col >= BOARD_SIZE ||
        dst_row < 0 || dst_row >= BOARD_SIZE || dst_col < 0 || dst_col >= BOARD_SIZE) {
        printf("Move out of bounds!\n");
        return false;
    }
    if (state->board[src_row][src_col] == EMPTY) {
        printf("No piece to move!\n");
        return false;
    }
    if (state->board[src_row][src_col] * state->board[dst_row][dst_col] > 0) {
        printf("Cannot move to a square occupied by own piece!\n");
        return false;
    }

    // Simple move validation (no check/checkmate)
    state->board[dst_row][dst_col] = state->board[src_row][src_col];
    state->board[src_row][src_col] = EMPTY;

    state->current_player = -state->current_player; // Switch player
    return true;
}

void get_move_input(char *input) {
    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, 100, stdin);
    strtok(input, "\n"); // Remove newline character
}

int convert_position(char c, int row) {
    return 8 - row; // Convert the rank from chess to array index
}

bool parse_move_input(char *input, int *src_row, int *src_col, int *dst_row, int *dst_col) {
    char src_col_char, dst_col_char;
    int src_row_int, dst_row_int;
    if (sscanf(input, "%c%d %c%d", &src_col_char, &src_row_int, &dst_col_char, &dst_row_int) == 4) {
        *src_col = src_col_char - 'a';
        *src_row = convert_position(src_row_int, src_row_int);
        *dst_col = dst_col_char - 'a';
        *dst_row = convert_position(dst_row_int, dst_row_int);
        return true;
    }
    return false;
}

int main() {
    GameState game;
    initialize_board(&game);

    char move_input[100];
    
    while (true) {
        print_board(&game);
        get_move_input(move_input);
        
        int src_row, src_col, dst_row, dst_col;
        if (!parse_move_input(move_input, &src_row, &src_col, &dst_row, &dst_col)) {
            printf("Invalid input format!\n");
            continue;
        }

        if (!move_piece(&game, src_row, src_col, dst_row, dst_col)) {
            printf("Move failed!\n");
        }
    }

    return 0;
}