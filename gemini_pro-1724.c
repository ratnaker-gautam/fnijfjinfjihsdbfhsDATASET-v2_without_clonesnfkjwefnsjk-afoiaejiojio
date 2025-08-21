//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char current_player;
} game_state;

void print_board(game_state* game) {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d  ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(game_state* game, int from_row, int from_col, int to_row, int to_col) {
    // Check if the move is within the bounds of the board.
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }

    // Check if the from and to squares are the same.
    if (from_row == to_row && from_col == to_col) {
        return 0;
    }

    // Check if the from square is empty.
    if (game->board[from_row][from_col] == EMPTY) {
        return 0;
    }

    // Check if the to square is empty.
    if (game->board[to_row][to_col] != EMPTY) {
        return 0;
    }

    // Check if the move is a diagonal move.
    if (abs(from_row - to_row) != 1 || abs(from_col - to_col) != 1) {
        return 0;
    }

    // Check if the move is a capture move.
    if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        if (game->board[mid_row][mid_col] == EMPTY) {
            return 0;
        }
    }

    // If all checks pass, the move is valid.
    return 1;
}

void make_move(game_state* game, int from_row, int from_col, int to_row, int to_col) {
    // Move the piece from the from square to the to square.
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = EMPTY;

    // If the move was a capture move, remove the captured piece from the board.
    if (abs(from_row - to_row) == 2 && abs(from_col - to_col) == 2) {
        int mid_row = (from_row + to_row) / 2;
        int mid_col = (from_col + to_col) / 2;
        game->board[mid_row][mid_col] = EMPTY;
    }

    // Switch the current player.
    game->current_player = (game->current_player == PLAYER1) ? PLAYER2 : PLAYER1;
}

int is_game_over(game_state* game) {
    // Check if there are any valid moves for either player.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == game->current_player) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        if (is_valid_move(game, i, j, k, l)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }

    // If there are no valid moves for either player, the game is over.
    return 1;
}

int main() {
    // Initialize the game state.
    game_state game;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game.board[i][j] = EMPTY;
            } else if (i < 3) {
                game.board[i][j] = PLAYER2;
            } else if (i > 4) {
                game.board[i][j] = PLAYER1;
            } else {
                game.board[i][j] = EMPTY;
            }
        }
    }
    game.current_player = PLAYER1;

    // Print the initial board.
    print_board(&game);

    // Get the player's move.
    while (!is_game_over(&game)) {
        int from_row, from_col, to_row, to_col;
        printf("Player %c's turn:\n", game.current_player);
        printf("Enter the from square (row, col): ");
        scanf("%d %d", &from_row, &from_col);
        printf("Enter the to square (row, col): ");
        scanf("%d %d", &to_row, &to_col);

        // Check if the move is valid.
        if (!is_valid_move(&game, from_row, from_col, to_row, to_col)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move.
        make_move(&game, from_row, from_col, to_row, to_col);

        // Print the updated board.
        print_board(&game);
    }

    // Check who won the game.
    if (game.current_player == PLAYER1) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }

    return 0;
}