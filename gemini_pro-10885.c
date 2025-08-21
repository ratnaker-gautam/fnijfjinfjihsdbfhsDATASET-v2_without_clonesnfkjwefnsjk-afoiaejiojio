//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size
#define TABLE_SIZE 5

// Define the player types
#define PLAYER_NONE 0
#define PLAYER_X 1
#define PLAYER_O 2

// Define the game states
#define GAME_IN_PROGRESS 0
#define GAME_OVER 1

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

// Declare the game board
int game_board[TABLE_SIZE * TABLE_SIZE];

// Declare the current player
int current_player = PLAYER_X;

// Declare the game state
int game_state = GAME_IN_PROGRESS;

// Function to initialize the game board
void initialize_game_board() {
    for (int i = 0; i < TABLE_SIZE * TABLE_SIZE; i++) {
        game_board[i] = PLAYER_NONE;
    }
}

// Function to print the game board
void print_game_board() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            if (game_board[i * TABLE_SIZE + j] == PLAYER_X) {
                printf("X ");
            } else if (game_board[i * TABLE_SIZE + j] == PLAYER_O) {
                printf("O ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to get the player input
int get_player_input() {
    int input;
    printf("Enter a number from 1 to 9: ");
    scanf("%d", &input);
    return input - 1;
}

// Function to check if the game is over
int check_game_over() {
    // Check if there is a winner
    for (int i = 0; i < 8; i++) {
        if (game_board[winning_combinations[i][0]] != PLAYER_NONE &&
            game_board[winning_combinations[i][0]] == game_board[winning_combinations[i][1]] &&
            game_board[winning_combinations[i][0]] == game_board[winning_combinations[i][2]]) {
            return game_board[winning_combinations[i][0]];
        }
    }

    // Check if there is a tie
    int tie = 1;
    for (int i = 0; i < TABLE_SIZE * TABLE_SIZE; i++) {
        if (game_board[i] == PLAYER_NONE) {
            tie = 0;
            break;
        }
    }
    if (tie) {
        return PLAYER_NONE;
    }

    // The game is still in progress
    return GAME_IN_PROGRESS;
}

// Function to play the game
void play_game() {
    initialize_game_board();

    while (game_state == GAME_IN_PROGRESS) {
        // Print the game board
        print_game_board();

        // Get the player input
        int input = get_player_input();

        // Check if the input is valid
        while (input < 0 || input >= TABLE_SIZE * TABLE_SIZE || game_board[input] != PLAYER_NONE) {
            printf("Invalid input. Please enter a number from 1 to 9: ");
            input = get_player_input();
        }

        // Place the player's symbol on the board
        game_board[input] = current_player;

        // Check if the game is over
        game_state = check_game_over();

        // Switch the current player
        current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Print the final game board
    print_game_board();

    // Print the winner
    if (game_state == PLAYER_X) {
        printf("Player X wins!\n");
    } else if (game_state == PLAYER_O) {
        printf("Player O wins!\n");
    } else {
        printf("Tie!\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}