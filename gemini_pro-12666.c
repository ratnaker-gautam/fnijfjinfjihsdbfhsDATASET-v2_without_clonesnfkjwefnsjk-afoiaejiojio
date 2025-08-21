//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} game_state;

void print_board(game_state* state) {
    printf("╔═══╤═══╤═══╤═══╤═══╤═══╤═══╤═══╗\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("║");
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c │", state->board[i][j]);
        }
        printf("\n╠═══╪═══╪═══╪═══╪═══╪═══╪═══╪═══╣\n");
    }
    printf("╚═══╧═══╧═══╧═══╧═══╧═══╧═══╧═══╝\n");
}

int is_valid_move(game_state* state, int x1, int y1, int x2, int y2) {
    // Check if the move is within the bounds of the board
    if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE || x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
        return 0;
    }

    // Check if the starting square is occupied by the current player's piece
    if (state->board[y1][x1] != state->current_player) {
        return 0;
    }

    // Check if the ending square is empty
    if (state->board[y2][x2] != EMPTY) {
        return 0;
    }

    // Check if the move is a diagonal move
    if (abs(x2 - x1) != abs(y2 - y1)) {
        return 0;
    }

    // Check if the move is a single-square move for a regular piece
    if (state->board[y1][x1] == PLAYER_ONE && (y2 - y1) == 1) {
        return 1;
    }

    // Check if the move is a double-square jump for a regular piece
    if (state->board[y1][x1] == PLAYER_ONE && (y2 - y1) == 2 && state->board[y1 + 1][x1 + 1] == PLAYER_TWO) {
        return 1;
    }

    // Check if the move is a single-square move for a king piece
    if (state->board[y1][x1] == PLAYER_ONE && (y2 - y1) == -1) {
        return 1;
    }

    // Check if the move is a double-square jump for a king piece
    if (state->board[y1][x1] == PLAYER_ONE && (y2 - y1) == -2 && state->board[y1 - 1][x1 + 1] == PLAYER_TWO) {
        return 1;
    }

    return 0;
}

void make_move(game_state* state, int x1, int y1, int x2, int y2) {
    // Move the piece from the starting square to the ending square
    state->board[y2][x2] = state->board[y1][x1];
    state->board[y1][x1] = EMPTY;

    // If the piece jumped over an opponent's piece, remove the opponent's piece from the board
    if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
        state->board[y1 + (y2 - y1) / 2][x1 + (x2 - x1) / 2] = EMPTY;
    }

    // If the piece reached the opposite side of the board, promote it to a king piece
    if (state->current_player == PLAYER_ONE && y2 == BOARD_SIZE - 1) {
        state->board[y2][x2] = 'K';
    } else if (state->current_player == PLAYER_TWO && y2 == 0) {
        state->board[y2][x2] = 'k';
    }

    // Swap the current player
    state->current_player = (state->current_player == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
}

int is_game_over(game_state* state) {
    // Check if either player has no more pieces
    int player_one_pieces = 0;
    int player_two_pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == PLAYER_ONE) {
                player_one_pieces++;
            } else if (state->board[i][j] == PLAYER_TWO) {
                player_two_pieces++;
            }
        }
    }
    if (player_one_pieces == 0 || player_two_pieces == 0) {
        return 1;
    }

    // Check if neither player has any valid moves
    int valid_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == state->current_player) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        if (is_valid_move(state, j, i, k, l)) {
                            valid_moves++;
                        }
                    }
                }
            }
        }
    }
    if (valid_moves == 0) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the game state
    game_state state;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                state.board[i][j] = EMPTY;
            } else {
                if (i < 3) {
                    state.board[i][j] = PLAYER_ONE;
                } else if (i > 4) {
                    state.board[i][j] = PLAYER_TWO;
                } else {
                    state.board[i][j] = EMPTY;
                }
            }
        }
    }
    state.current_player = PLAYER_ONE;

    // Print the initial board state
    print_board(&state);

    // Main game loop
    while (!is_game_over(&state)) {
        // Get the player's move
        int x1, y1, x2, y2;
        printf("%s's turn:\n", (state.current_player == PLAYER_ONE) ? "Player One" : "Player Two");
        printf("Enter the starting square (row, column): ");
        scanf("%d %d", &x1, &y1);
        printf("Enter the ending square (row, column): ");
        scanf("%d %d", &x2, &y2);

        // Validate the move
        if (!is_valid_move(&state, x1, y1, x2, y2)) {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        make_move(&state, x1, y1, x2, y2);

        // Print the updated board state
        print_board(&state);
    }

    // Print the game over message
    if (state.current_player == PLAYER_ONE) {
        printf("Player Two wins!\n");
    } else {
        printf("Player One wins!\n");
    }

    return 0;
}