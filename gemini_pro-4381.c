//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player colors
#define WHITE 1
#define BLACK 2

// Define the board data structure
typedef struct {
    int color; // The color of the piece on the square
    int king; // Is the piece a king?
} square;

// Define the game state structure
typedef struct {
    square board[BOARD_SIZE][BOARD_SIZE]; // The board
    int current_player; // The current player
    int winner; // The winner of the game
} game_state;

// Initialize the game state
void init_game_state(game_state *state) {
    // Set all squares to empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            state->board[i][j].color = 0;
            state->board[i][j].king = 0;
        }
    }

    // Set the initial piece positions
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                state->board[i][j].color = BLACK;
            }
        }
    }

    for (int i = 5; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                state->board[i][j].color = WHITE;
            }
        }
    }

    // Set the current player
    state->current_player = WHITE;

    // Set the winner
    state->winner = 0;
}

// Print the game state
void print_game_state(game_state *state) {
    // Print the board
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j].color == WHITE) {
                printf("W ");
            } else if (state->board[i][j].color == BLACK) {
                printf("B ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    // Print the current player
    printf("Current player: ");
    if (state->current_player == WHITE) {
        printf("White\n");
    } else {
        printf("Black\n");
    }

    // Print the winner
    if (state->winner != 0) {
        printf("Winner: ");
        if (state->winner == WHITE) {
            printf("White\n");
        } else {
            printf("Black\n");
        }
    }
}

// Get a move from the player
void get_move(game_state *state, int *from_x, int *from_y, int *to_x, int *to_y) {
    // Get the from square
    printf("Enter the from square (e.g. a1): ");
    scanf("%c%d", from_x, from_y);

    // Get the to square
    printf("Enter the to square (e.g. b2): ");
    scanf("%c%d", to_x, to_y);
}

// Make a move
void make_move(game_state *state, int from_x, int from_y, int to_x, int to_y) {
    // Move the piece
    state->board[to_y][to_x].color = state->board[from_y][from_x].color;
    state->board[to_y][to_x].king = state->board[from_y][from_x].king;
    state->board[from_y][from_x].color = 0;
    state->board[from_y][from_x].king = 0;

    // Check if the piece became a king
    if (state->board[to_y][to_x].color == WHITE && to_y == 0) {
        state->board[to_y][to_x].king = 1;
    } else if (state->board[to_y][to_x].color == BLACK && to_y == 7) {
        state->board[to_y][to_x].king = 1;
    }

    // Check if the move resulted in a capture
    if (abs(from_x - to_x) == 2 && abs(from_y - to_y) == 2) {
        int capture_x = (from_x + to_x) / 2;
        int capture_y = (from_y + to_y) / 2;
        state->board[capture_y][capture_x].color = 0;
        state->board[capture_y][capture_x].king = 0;
    }

    // Check if the game is over
    int white_count = 0;
    int black_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j].color == WHITE) {
                white_count++;
            } else if (state->board[i][j].color == BLACK) {
                black_count++;
            }
        }
    }

    if (white_count == 0) {
        state->winner = BLACK;
    } else if (black_count == 0) {
        state->winner = WHITE;
    }
}

// Main game loop
void game_loop(game_state *state) {
    // Initialize the game state
    init_game_state(state);

    // Print the game state
    print_game_state(state);

    // While the game is not over
    while (state->winner == 0) {
        // Get a move from the player
        int from_x, from_y, to_x, to_y;
        get_move(state, &from_x, &from_y, &to_x, &to_y);

        // Make the move
        make_move(state, from_x, from_y, to_x, to_y);

        // Print the game state
        print_game_state(state);

        // Switch the current player
        state->current_player = 3 - state->current_player;
    }
}

// Main function
int main() {
    // Create a game state
    game_state state;

    // Start the game loop
    game_loop(&state);

    return 0;
}