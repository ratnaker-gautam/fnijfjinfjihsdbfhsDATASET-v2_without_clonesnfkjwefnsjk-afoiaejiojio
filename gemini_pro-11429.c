//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the maximum number of characters in a player's name
#define MAX_NAME_LENGTH 20

// Define the maximum number of characters in a pattern
#define MAX_PATTERN_LENGTH 100

// Define the structure of a player
typedef struct {
    char name[MAX_NAME_LENGTH];
    char pattern[MAX_PATTERN_LENGTH];
    int score;
} player_t;

// Define the structure of the game
typedef struct {
    player_t players[MAX_PLAYERS];
    int num_players;
    char pattern[MAX_PATTERN_LENGTH];
} game_t;

// Function to initialize the game
void init_game(game_t *game) {
    // Initialize the number of players to 0
    game->num_players = 0;

    // Initialize the pattern to an empty string
    strcpy(game->pattern, "");
}

// Function to add a player to the game
void add_player(game_t *game, char *name, char *pattern) {
    // Check if the number of players has reached the maximum
    if (game->num_players == MAX_PLAYERS) {
        printf("Error: Maximum number of players reached.\n");
        return;
    }

    // Copy the player's name and pattern to the game structure
    strcpy(game->players[game->num_players].name, name);
    strcpy(game->players[game->num_players].pattern, pattern);

    // Increment the number of players
    game->num_players++;
}

// Function to start the game
void start_game(game_t *game) {
    // Check if there are enough players to start the game
    if (game->num_players < 2) {
        printf("Error: Not enough players to start the game.\n");
        return;
    }

    // Generate a random pattern
    int pattern_length = rand() % MAX_PATTERN_LENGTH + 1;
    for (int i = 0; i < pattern_length; i++) {
        game->pattern[i] = 'A' + rand() % 26;
    }

    // Display the pattern to the players
    printf("Pattern: %s\n", game->pattern);
}

// Function to end the game
void end_game(game_t *game) {
    // Calculate the score for each player
    for (int i = 0; i < game->num_players; i++) {
        int score = 0;
        for (int j = 0; j < strlen(game->pattern); j++) {
            if (game->players[i].pattern[j] == game->pattern[j]) {
                score++;
            }
        }
        game->players[i].score = score;
    }

    // Display the results of the game
    printf("Results:\n");
    for (int i = 0; i < game->num_players; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }
}

// Main function
int main() {
    // Initialize the game
    game_t game;
    init_game(&game);

    // Add players to the game
    add_player(&game, "Player 1", "ABCDE");
    add_player(&game, "Player 2", "FGHIJ");
    add_player(&game, "Player 3", "KLMNO");
    add_player(&game, "Player 4", "PQRST");

    // Start the game
    start_game(&game);

    // End the game
    end_game(&game);

    return 0;
}