//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the maximum length of a player's name
#define MAX_NAME_LENGTH 20

// Define the maximum length of a player's input
#define MAX_INPUT_LENGTH 100

// Define the number of rounds in the game
#define NUM_ROUNDS 10

// Define the minimum and maximum values for the dice roll
#define MIN_DICE_ROLL 1
#define MAX_DICE_ROLL 6

// Define the player struct
typedef struct player {
    char name[MAX_NAME_LENGTH];
    int score;
} player_t;

// Define the game struct
typedef struct game {
    player_t players[MAX_PLAYERS];
    int current_round;
    int current_player;
} game_t;

// Create a new game
game_t* create_game() {
    game_t* game = malloc(sizeof(game_t));
    if (game == NULL) {
        return NULL;
    }

    // Initialize the game's members
    game->current_round = 1;
    game->current_player = 0;

    // Create the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t* player = &game->players[i];

        // Prompt the player for their name
        printf("Enter the name of player %d: ", i + 1);
        fgets(player->name, MAX_NAME_LENGTH, stdin);

        // Remove the newline character from the player's name
        player->name[strcspn(player->name, "\n")] = '\0';

        // Initialize the player's score
        player->score = 0;
    }

    return game;
}

// Destroy a game
void destroy_game(game_t* game) {
    if (game != NULL) {
        // Free the players
        for (int i = 0; i < MAX_PLAYERS; i++) {
            free(&game->players[i]);
        }

        // Free the game
        free(game);
    }
}

// Start a game
void start_game(game_t* game) {
    // Loop through the rounds
    for (int i = 0; i < NUM_ROUNDS; i++) {
        // Loop through the players
        for (int j = 0; j < MAX_PLAYERS; j++) {
            // Get the current player
            player_t* player = &game->players[j];

            // Prompt the player to roll the dice
            printf("%s, it's your turn to roll the dice. Press any key to continue: ", player->name);
            getchar();

            // Roll the dice
            int dice_roll = rand() % (MAX_DICE_ROLL - MIN_DICE_ROLL + 1) + MIN_DICE_ROLL;

            // Add the dice roll to the player's score
            player->score += dice_roll;

            // Display the player's score
            printf("%s rolled a %d and now has a score of %d.\n", player->name, dice_roll, player->score);
        }

        // Increment the current round
        game->current_round++;
    }
}

// Get the winner of the game
player_t* get_winner(game_t* game) {
    // Find the player with the highest score
    player_t* winner = NULL;
    int highest_score = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t* player = &game->players[i];
        if (player->score > highest_score) {
            winner = player;
            highest_score = player->score;
        }
    }

    return winner;
}

// Display the winner of the game
void display_winner(game_t* game) {
    // Get the winner of the game
    player_t* winner = get_winner(game);

    // Display the winner's name
    printf("The winner of the game is %s!\n", winner->name);
}

// Main function
int main() {
    // Create a new game
    game_t* game = create_game();
    if (game == NULL) {
        fprintf(stderr, "Error creating game.\n");
        return EXIT_FAILURE;
    }

    // Start the game
    start_game(game);

    // Display the winner of the game
    display_winner(game);

    // Destroy the game
    destroy_game(game);

    return EXIT_SUCCESS;
}