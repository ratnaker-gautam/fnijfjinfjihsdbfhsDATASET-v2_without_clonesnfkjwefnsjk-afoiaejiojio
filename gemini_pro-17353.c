//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0

// The board is represented as a 2D array of integers.
// Each element of the array can be one of the following:
// - RED: A red checker piece.
// - BLACK: A black checker piece.
// - EMPTY: An empty square.
int board[BOARD_SIZE][BOARD_SIZE];

// The player's turn is represented by an integer.
// - RED: The red player's turn.
// - BLACK: The black player's turn.
int player_turn = RED;

// The game loop.
void game_loop() {
    while (1) {
        // Print the board.
        print_board();

        // Get the player's move.
        get_move();

        // Make the move.
        make_move();

        // Check if the game is over.
        if (game_over()) {
            break;
        }

        // Switch the player's turn.
        player_turn = (player_turn == RED) ? BLACK : RED;
    }
}

// Print the board.
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case RED:
                    printf("R ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf("- ");
                    break;
            }
        }
        printf("\n");
    }
}

// Get the player's move.
void get_move() {
    int from_row, from_col, to_row, to_col;

    printf("Player %d's turn. Enter your move (e.g. 1 2 3 4): ", player_turn);
    scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

    // Validate the move.
    if (!valid_move(from_row, from_col, to_row, to_col)) {
        printf("Invalid move. Please try again.\n");
        get_move();
    }
}

// Make the move.
void make_move() {
    // Get the player's move.
    int from_row, from_col, to_row, to_col;
    get_move();

    // Move the checker piece.
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = EMPTY;
}

// Check if the game is over.
int game_over() {
    // Check if there are any red checker pieces left.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == RED) {
                return 0;
            }
        }
    }

    // Check if there are any black checker pieces left.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK) {
                return 0;
            }
        }
    }

    // The game is over. Return the winner.
    return (player_turn == RED) ? BLACK : RED;
}

// Check if a move is valid.
int valid_move(int from_row, int from_col, int to_row, int to_col) {
    // Check if the from and to squares are on the board.
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }

    // Check if the from square contains a checker piece.
    if (board[from_row][from_col] == EMPTY) {
        return 0;
    }

    // Check if the to square is empty.
    if (board[to_row][to_col] != EMPTY) {
        return 0;
    }

    // Check if the move is diagonal.
    if (from_row != to_row && from_col != to_col) {
        return 0;
    }

    // Check if the move is in the player's direction.
    if (player_turn == RED && from_row >= to_row) {
        return 0;
    }
    if (player_turn == BLACK && from_row <= to_row) {
        return 0;
    }

    // The move is valid.
    return 1;
}

// Main function.
int main() {
    // Initialize the board.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY;
            } else if (i < 3) {
                board[i][j] = BLACK;
            } else if (i >= 5) {
                board[i][j] = RED;
            }
        }
    }

    // Start the game loop.
    game_loop();

    // Print the winner.
    printf("Player %d wins!\n", game_over());

    return 0;
}