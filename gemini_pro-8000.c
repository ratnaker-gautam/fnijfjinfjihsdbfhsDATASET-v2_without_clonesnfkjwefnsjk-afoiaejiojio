//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

// Board size
#define BOARD_SIZE 8

// Player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Game state
enum game_state {
    GAME_IN_PROGRESS,
    PLAYER_ONE_WINS,
    PLAYER_TWO_WINS,
    DRAW
};

// Game board
char board[BOARD_SIZE][BOARD_SIZE];

// Current player
char current_player;

// Game state
enum game_state state;

// Initialize the game board
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else {
                if (i < 3) {
                    board[i][j] = PLAYER_TWO;
                } else if (i > 4) {
                    board[i][j] = PLAYER_ONE;
                } else {
                    board[i][j] = ' ';
                }
            }
        }
    }
}

// Print the game board
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Get the player's move
void get_move(int *x, int *y) {
    printf("Enter the coordinates of your move (x, y): ");
    scanf("%d %d", x, y);
}

// Check if the move is valid
int is_valid_move(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == ' ';
}

// Make the move
void make_move(int x, int y) {
    board[x][y] = current_player;
}

// Check if the game is over
enum game_state check_game_over() {
    // Check if there are no more valid moves for either player
    int no_valid_moves = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ' && is_valid_move(i, j)) {
                no_valid_moves = 0;
            }
        }
    }

    if (no_valid_moves) {
        return DRAW;
    }

    // Check if one player has captured all of the other player's pieces
    int player_one_pieces = 0;
    int player_two_pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_ONE) {
                player_one_pieces++;
            } else if (board[i][j] == PLAYER_TWO) {
                player_two_pieces++;
            }
        }
    }

    if (player_one_pieces == 0) {
        return PLAYER_TWO_WINS;
    } else if (player_two_pieces == 0) {
        return PLAYER_ONE_WINS;
    }

    return GAME_IN_PROGRESS;
}

// Main game loop
void game_loop() {
    initialize_board();
    print_board();

    while (state == GAME_IN_PROGRESS) {
        // Get the current player's move
        int x, y;
        get_move(&x, &y);

        // Check if the move is valid
        if (is_valid_move(x, y)) {
            // Make the move
            make_move(x, y);

            // Check if the game is over
            state = check_game_over();

            // Print the game board
            print_board();
        } else {
            printf("Invalid move. Try again.\n");
        }

        // Switch the current player
        current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
    }

    // Print the game over message
    switch (state) {
        case PLAYER_ONE_WINS:
            printf("Player One wins!\n");
            break;
        case PLAYER_TWO_WINS:
            printf("Player Two wins!\n");
            break;
        case DRAW:
            printf("Draw!\n");
            break;
    }
}

// Main function
int main() {
    game_loop();
    return 0;
}