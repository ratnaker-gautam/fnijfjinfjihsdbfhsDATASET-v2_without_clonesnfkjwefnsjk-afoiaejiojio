//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: surrealist
// Welcome to the Surrealist Table Game!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 10
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER_A 'A'
#define PLAYER_B 'B'

// Define the game state
#define GAME_NOT_STARTED 0
#define GAME_IN_PROGRESS 1
#define GAME_OVER 2

// Define the game winner
#define NO_WINNER 0
#define PLAYER_A_WINS 1
#define PLAYER_B_WINS 2

// Random number generator
int rand_range(int min, int max) {
    int range = max - min + 1;
    return rand() % range + min;
}

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Place the player pieces in the center of the board
    board[BOARD_SIZE / 2][BOARD_SIZE / 2] = PLAYER_A;
    board[BOARD_SIZE / 2 + 1][BOARD_SIZE / 2 + 1] = PLAYER_B;
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Get the player's move
int get_move(int player) {
    char move;
    while (1) {
        printf("Player %c, enter your move (w, a, s, d, q): ", player);
        scanf(" %c", &move);
        if (move == 'w' || move == 'a' || move == 's' || move == 'd' || move == 'q') {
            return move;
        }
        printf("Invalid move. Please enter a valid move.\n");
    }
}

// Make a move
void make_move(int player, int move) {
    int row = -1;
    int col = -1;

    switch (move) {
        case 'w':
            row--;
            break;
        case 'a':
            col--;
            break;
        case 's':
            row++;
            break;
        case 'd':
            col++;
            break;
    }

    board[row][col] = player;
}

// Check if the game is over
int is_game_over() {
    // Check if either player has reached the edge of the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == PLAYER_A || board[i][BOARD_SIZE - 1] == PLAYER_A) {
            return PLAYER_A_WINS;
        }
        if (board[0][i] == PLAYER_B || board[BOARD_SIZE - 1][i] == PLAYER_B) {
            return PLAYER_B_WINS;
        }
    }

    // Check if there are no more empty spaces on the board
    int num_empty_spaces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_spaces++;
            }
        }
    }

    if (num_empty_spaces == 0) {
        return NO_WINNER;
    }

    // The game is not over
    return GAME_IN_PROGRESS;
}

// Get the winner of the game
int get_winner() {
    int game_state = is_game_over();
    if (game_state == PLAYER_A_WINS) {
        return PLAYER_A;
    } else if (game_state == PLAYER_B_WINS) {
        return PLAYER_B;
    } else {
        return NO_WINNER;
    }
}

// Play the game
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Set the game state to in progress
    int game_state = GAME_IN_PROGRESS;

    // Play the game until it is over
    while (game_state == GAME_IN_PROGRESS) {
        // Get the player A's move
        int player_a_move = get_move(PLAYER_A);

        // Make the move
        make_move(PLAYER_A, player_a_move);

        // Print the game board
        print_board();

        // Check if the game is over
        game_state = is_game_over();

        // If the game is not over, get the player B's move
        if (game_state == GAME_IN_PROGRESS) {
            // Get the player B's move
            int player_b_move = get_move(PLAYER_B);

            // Make the move
            make_move(PLAYER_B, player_b_move);
        }
    }

    // Print the winner of the game
    int winner = get_winner();
    if (winner == PLAYER_A) {
        printf("Player A wins!\n");
    } else if (winner == PLAYER_B) {
        printf("Player B wins!\n");
    } else {
        printf("No winner!\n");
    }

    return 0;
}