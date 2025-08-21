//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: asynchronous
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Board dimensions
#define BOARD_SIZE 8

// Player types
typedef enum {
    EMPTY,
    BLACK,
    RED,
} player_t;

// Board state
player_t board[BOARD_SIZE][BOARD_SIZE];

// Player turn
player_t turn = BLACK;

// Initialize the board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Set the initial positions of the pieces
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = RED;
            board[BOARD_SIZE - 1 - i][j] = BLACK;
        }
    }
}

// Print the board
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
                case EMPTY:
                    printf(". ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case RED:
                    printf("R ");
                    break;
            }
        }
        printf("\n");
    }
}

// Get the player at a given position
player_t get_player(int x, int y) {
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return EMPTY;
    }

    return board[x][y];
}

// Set the player at a given position
void set_player(int x, int y, player_t player) {
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return;
    }

    board[x][y] = player;
}

// Check if a move is valid
bool is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    // Check if the move is diagonal
    if (abs(to_x - from_x) != abs(to_y - from_y)) {
        return false;
    }

    // Check if the move is one square in the forward direction
    if (turn == BLACK && to_y - from_y != 1) {
        return false;
    }

    if (turn == RED && from_y - to_y != 1) {
        return false;
    }

    // Check if the destination square is empty
    if (get_player(to_x, to_y) != EMPTY) {
        return false;
    }

    // Check if the path is clear
    if (abs(to_x - from_x) == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;

        if (get_player(mid_x, mid_y) == EMPTY) {
            return false;
        }
    }

    return true;
}

// Make a move
void make_move(int from_x, int from_y, int to_x, int to_y) {
    // Check if the move is valid
    if (!is_valid_move(from_x, from_y, to_x, to_y)) {
        return;
    }

    // Make the move
    set_player(to_x, to_y, get_player(from_x, from_y));
    set_player(from_x, from_y, EMPTY);

    // Check if the move resulted in a capture
    if (abs(to_x - from_x) == 2) {
        int mid_x = (from_x + to_x) / 2;
        int mid_y = (from_y + to_y) / 2;

        set_player(mid_x, mid_y, EMPTY);
    }

    // Switch turns
    turn = turn == BLACK ? RED : BLACK;
}

// Check if the game is over
bool is_game_over() {
    // Check if either player has no more pieces
    int black_count = 0;
    int red_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (get_player(i, j) == BLACK) {
                black_count++;
            } else if (get_player(i, j) == RED) {
                red_count++;
            }
        }
    }

    if (black_count == 0 || red_count == 0) {
        return true;
    }

    // Check if neither player can move
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (get_player(i, j) == turn) {
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (is_valid_move(i, j, i + k, j + l)) {
                            return false;
                        }
                    }
                }
            }
        }
    }

    return true;
}

// Get the winner of the game
player_t get_winner() {
    // Check if the game is over
    if (!is_game_over()) {
        return EMPTY;
    }

    // Check if either player has no more pieces
    int black_count = 0;
    int red_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (get_player(i, j) == BLACK) {
                black_count++;
            } else if (get_player(i, j) == RED) {
                red_count++;
            }
        }
    }

    if (black_count == 0) {
        return RED;
    } else if (red_count == 0) {
        return BLACK;
    } else {
        return EMPTY;
    }
}

// Play the game
void play_game() {
    // Initialize the board
    init_board();

    // Print the board
    print_board();

    // Main game loop
    while (!is_game_over()) {
        // Get the player's move
        int from_x, from_y, to_x, to_y;
        printf("Enter your move (from_x, from_y, to_x, to_y): ");
        scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);

        // Make the move
        make_move(from_x, from_y, to_x, to_y);

        // Print the board
        print_board();
    }

    // Check for winner
    player_t winner = get_winner();
    if (winner == BLACK) {
        printf("Black wins!\n");
    } else if (winner == RED) {
        printf("Red wins!\n");
    } else {
        printf("Draw!\n");
    }
}

// Main function
int main() {
    play_game();
    return 0;
}