//GEMINI-pro DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 3

// Define the player symbols
#define PLAYER1_SYMBOL 'X'
#define PLAYER2_SYMBOL 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER1_WINS 1
#define GAME_STATE_PLAYER2_WINS 2
#define GAME_STATE_TIE 3

// Define the winning combinations
int winning_combinations[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};

// Create a new game board
char board[BOARD_SIZE * BOARD_SIZE];

// Initialize the game state
int game_state = GAME_STATE_PLAYING;

// Get the player's input
int get_player_input(char player_symbol) {
    int input;

    // Prompt the player for input
    printf("Player %c, enter a number from 1 to 9: ", player_symbol);
    scanf("%d", &input);

    // Validate the player's input
    while (input < 1 || input > BOARD_SIZE * BOARD_SIZE || board[input - 1] != ' ') {
        printf("Invalid input. Please enter a number from 1 to 9: ");
        scanf("%d", &input);
    }

    return input - 1;
}

// Update the game board
void update_board(int player_input, char player_symbol) {
    // Place the player's symbol on the board
    board[player_input] = player_symbol;
}

// Check for a winner
int check_for_winner() {
    for (int i = 0; i < 8; i++) {
        if (board[winning_combinations[i][0]] == board[winning_combinations[i][1]] && board[winning_combinations[i][1]] == board[winning_combinations[i][2]] && board[winning_combinations[i][0]] != ' ') {
            return board[winning_combinations[i][0]] == PLAYER1_SYMBOL ? GAME_STATE_PLAYER1_WINS : GAME_STATE_PLAYER2_WINS;
        }
    }

    return GAME_STATE_PLAYING;
}

// Check for a tie
int check_for_tie() {
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        if (board[i] == ' ') {
            return GAME_STATE_PLAYING;
        }
    }

    return GAME_STATE_TIE;
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i * BOARD_SIZE + j]);
        }
        printf("\n");
    }
}

// Play the game
void play_game() {
    // Initialize the game board
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        board[i] = ' ';
    }

    // Play the game until there is a winner or a tie
    while (game_state == GAME_STATE_PLAYING) {
        // Get the player 1's input
        int player1_input = get_player_input(PLAYER1_SYMBOL);

        // Update the game board
        update_board(player1_input, PLAYER1_SYMBOL);

        // Check for a winner
        game_state = check_for_winner();

        // If there is no winner, get the player 2's input
        if (game_state == GAME_STATE_PLAYING) {
            // Get the player 2's input
            int player2_input = get_player_input(PLAYER2_SYMBOL);

            // Update the game board
            update_board(player2_input, PLAYER2_SYMBOL);

            // Check for a winner
            game_state = check_for_winner();
        }
    }

    // Print the game board
    print_board();

    // Announce the winner
    if (game_state == GAME_STATE_PLAYER1_WINS) {
        printf("Player 1 wins!\n");
    } else if (game_state == GAME_STATE_PLAYER2_WINS) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}