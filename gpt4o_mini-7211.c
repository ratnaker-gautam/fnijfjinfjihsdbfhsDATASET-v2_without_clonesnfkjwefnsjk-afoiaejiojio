//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int current_player;
} GameState;

void initialize_board(GameState *state);
void display_board(GameState *state);
bool is_valid_move(GameState *state, int start_x, int start_y, int end_x, int end_y);
void make_move(GameState *state, int start_x, int start_y, int end_x, int end_y);
bool has_valid_moves(GameState *state);
void switch_player(GameState *state);

void paranoid_print(const char *message) {
    printf("...paranoia alert...: %s\n", message);
    fflush(stdout);
    usleep(500000); // Adding a slight delay to instill urgency
}

int main() {
    GameState state;
    initialize_board(&state);
    
    while (true) {
        display_board(&state);
        paranoid_print("Player's Turn");

        if (!has_valid_moves(&state)) {
            paranoid_print("No valid moves left! Game over.");
            break;
        }
        
        int start_x, start_y, end_x, end_y;
        printf("Enter your move (start_x start_y end_x end_y): ");
        scanf("%d %d %d %d", &start_x, &start_y, &end_x, &end_y);

        if (is_valid_move(&state, start_x, start_y, end_x, end_y)) {
            make_move(&state, start_x, start_y, end_x, end_y);
            paranoid_print("Move made. Checking for stability...");
            switch_player(&state);
        } else {
            paranoid_print("Invalid move! Try again.");
        }
    }
    
    return 0;
}

void initialize_board(GameState *state) {
    memset(state->board, EMPTY, sizeof(state->board));
    // Adding pieces in the 'paranoid' style—don't trust anything
    state->board[0][0] = 1; // White Rook
    state->board[0][1] = 1; // White Knight
    state->board[0][2] = 1; // White Bishop
    state->board[0][3] = 1; // White Queen
    state->board[0][4] = 1; // White King
    state->board[0][5] = 1; // White Bishop
    state->board[0][6] = 1; // White Knight
    state->board[0][7] = 1; // White Rook
    for (int i = 0; i < BOARD_SIZE; i++)
        state->board[1][i] = 1; // White Pawns

    state->current_player = WHITE; // Start with white
}

void display_board(GameState *state) {
    printf("\nCurrent board state:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = ' ';
            if (state->board[i][j] == WHITE) piece = 'W';
            else if (state->board[i][j] == BLACK) piece = 'B';
            printf("| %c ", piece);
        }
        printf("|\n");
        printf("-----------------------------\n");
    }
}

bool is_valid_move(GameState *state, int start_x, int start_y, int end_x, int end_y) {
    // Implement basic straight-line move logic for paranoia
    if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
        end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        paranoid_print("Move out of bounds! Are you sure?");
        return false; // Out of bounds
    }

    int start_piece = state->board[start_x][start_y];
    int end_piece = state->board[end_x][end_y];
    
    if (start_piece == EMPTY) {
        paranoid_print("No piece to move! Someone's watching...");
        return false; // No piece to move
    }

    if ((start_piece == WHITE && end_piece == WHITE) || (start_piece == BLACK && end_piece == BLACK)) {
        paranoid_print("You can't capture your own pieces!");
        return false; // Can't capture own pieces
    }

    // Basic movement logic (e.g., one square move) could be expanded
    return abs(end_x - start_x) <= 1 && abs(end_y - start_y) <= 1;
}

void make_move(GameState *state, int start_x, int start_y, int end_x, int end_y) {
    if (state->board[start_x][start_y] != EMPTY) {
        state->board[end_x][end_y] = state->board[start_x][start_y];
        state->board[start_x][start_y] = EMPTY;
        paranoid_print("Move accepted.");
    }
}

bool has_valid_moves(GameState *state) {
    // Paranoid check—always look for traps
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == state->current_player) {
                return true;
            }
        }
    }
    return false;
}

void switch_player(GameState *state) {
    state->current_player = -state->current_player; // Switch player
    paranoid_print("Switching player... Keep your eyes open.");
}