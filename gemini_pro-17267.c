//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 8

// Define the number of players
#define NUM_PLAYERS 2

// Define the player types
typedef enum {
    HUMAN,
    COMPUTER
} player_type;

// Define the game state
typedef enum {
    IN_PROGRESS,
    PLAYER_1_WIN,
    PLAYER_2_WIN,
    DRAW
} game_state;

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the player turns
int player_turns[NUM_PLAYERS];

// Define the player names
char player_names[NUM_PLAYERS][20];

// Initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Print the game board
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Get the player input
int get_player_input(player_type player) {
    int input;

    if (player == HUMAN) {
        printf("%s, enter your move: ", player_names[player]);
        scanf("%d", &input);
    } else {
        // Computer player makes a random move
        srand(time(NULL));
        input = rand() % BOARD_SIZE;
    }

    return input;
}

// Check if the move is valid
int is_valid_move(int move) {
    return move >= 0 && move < BOARD_SIZE && board[move][0] == 0;
}

// Make a move
void make_move(int player, int move) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        if (board[i][move] == 0) {
            board[i][move] = player + 1;
            break;
        }
    }
}

// Check if the game is over
game_state is_game_over() {
    // Check for a horizontal win
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == board[i][0] && board[i][0] != 0) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return board[i][0] == 1 ? PLAYER_1_WIN : PLAYER_2_WIN;
        }
    }

    // Check for a vertical win
    for (int j = 0; j < BOARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (board[i][j] == board[0][j] && board[0][j] != 0) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return board[0][j] == 1 ? PLAYER_1_WIN : PLAYER_2_WIN;
        }
    }

    // Check for a diagonal win
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == board[0][0] && board[0][0] != 0) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return board[0][0] == 1 ? PLAYER_1_WIN : PLAYER_2_WIN;
    }

    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][BOARD_SIZE - 1 - i] == board[0][BOARD_SIZE - 1] && board[0][BOARD_SIZE - 1] != 0) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return board[0][BOARD_SIZE - 1] == 1 ? PLAYER_1_WIN : PLAYER_2_WIN;
    }

    // Check for a draw
    int full = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                full = 0;
            }
        }
    }
    if (full) {
        return DRAW;
    }

    // The game is still in progress
    return IN_PROGRESS;
}

// Play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Get the player names
    printf("Enter the name of player 1: ");
    scanf("%s", player_names[0]);
    printf("Enter the name of player 2: ");
    scanf("%s", player_names[1]);

    // Set the player turns
    player_turns[0] = 1;
    player_turns[1] = 2;

    // Play the game until it is over
    game_state state = IN_PROGRESS;
    while (state == IN_PROGRESS) {
        // Print the game board
        print_board();

        // Get the player input
        int move = get_player_input(player_turns[0] - 1);

        // Check if the move is valid
        if (!is_valid_move(move)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        make_move(player_turns[0] - 1, move);

        // Check if the game is over
        state = is_game_over();

        // Switch to the other player's turn
        player_turns[0] = player_turns[1];
        player_turns[1] = player_turns[0];
    }

    // Print the game result
    switch (state) {
        case PLAYER_1_WIN:
            printf("%s wins!\n", player_names[0]);
            break;
        case PLAYER_2_WIN:
            printf("%s wins!\n", player_names[1]);
            break;
        case DRAW:
            printf("Draw!\n");
            break;
    }
}

int main() {
    // Play the game
    play_game();

    return 0;
}