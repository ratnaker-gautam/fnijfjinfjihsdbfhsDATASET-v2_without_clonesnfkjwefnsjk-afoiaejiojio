//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the maximum number of digits in a hexadecimal number
#define MAX_DIGITS 8

// Define the structure of a player
typedef struct {
    char name[32];
    int score;
    char hexadecimal[MAX_DIGITS + 1];
} player_t;

// Define the structure of the game state
typedef struct {
    player_t players[MAX_PLAYERS];
    int num_players;
    int current_player;
    char target_hexadecimal[MAX_DIGITS + 1];
} game_state_t;

// Function to initialize the game state
void init_game_state(game_state_t *game_state) {
    // Initialize the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(game_state->players[i].name, "");
        game_state->players[i].score = 0;
        strcpy(game_state->players[i].hexadecimal, "");
    }

    // Set the number of players to 0
    game_state->num_players = 0;

    // Set the current player to -1 (no current player)
    game_state->current_player = -1;

    // Set the target hexadecimal number to an empty string
    strcpy(game_state->target_hexadecimal, "");
}

// Function to add a player to the game state
int add_player(game_state_t *game_state, char *name) {
    // Check if the number of players has reached the maximum
    if (game_state->num_players >= MAX_PLAYERS) {
        return -1;
    }

    // Copy the player's name to the game state
    strcpy(game_state->players[game_state->num_players].name, name);

    // Increment the number of players
    game_state->num_players++;

    return 0;
}

// Function to set the current player
void set_current_player(game_state_t *game_state, int player_index) {
    // Check if the player index is valid
    if (player_index < 0 || player_index >= game_state->num_players) {
        return;
    }

    // Set the current player
    game_state->current_player = player_index;
}

// Function to set the target hexadecimal number
void set_target_hexadecimal(game_state_t *game_state, char *hexadecimal) {
    // Copy the hexadecimal number to the game state
    strcpy(game_state->target_hexadecimal, hexadecimal);
}

// Function to check if a hexadecimal number is valid
int is_valid_hexadecimal(char *hexadecimal) {
    // Check if the length of the hexadecimal number is valid
    if (strlen(hexadecimal) > MAX_DIGITS) {
        return 0;
    }

    // Check if the hexadecimal number contains only valid characters
    for (int i = 0; i < strlen(hexadecimal); i++) {
        if (!((hexadecimal[i] >= '0' && hexadecimal[i] <= '9') || (hexadecimal[i] >= 'A' && hexadecimal[i] <= 'F') || (hexadecimal[i] >= 'a' && hexadecimal[i] <= 'f'))) {
            return 0;
        }
    }

    return 1;
}

// Function to convert a hexadecimal number to an integer
int hexadecimal_to_integer(char *hexadecimal) {
    int value = 0;
    for (int i = 0; i < strlen(hexadecimal); i++) {
        int digit_value;
        if (hexadecimal[i] >= '0' && hexadecimal[i] <= '9') {
            digit_value = hexadecimal[i] - '0';
        } else if (hexadecimal[i] >= 'A' && hexadecimal[i] <= 'F') {
            digit_value = hexadecimal[i] - 'A' + 10;
        } else if (hexadecimal[i] >= 'a' && hexadecimal[i] <= 'f') {
            digit_value = hexadecimal[i] - 'a' + 10;
        }
        value = value * 16 + digit_value;
    }
    return value;
}

// Function to check if a player's guess is correct
int is_correct_guess(char *guess, char *target) {
    return strcmp(guess, target) == 0;
}

// Function to update the score of a player
void update_score(player_t *player, int points) {
    player->score += points;
}

// Function to print the game state
void print_game_state(game_state_t *game_state) {
    printf("Current player: %s\n", game_state->players[game_state->current_player].name);
    printf("Target hexadecimal: %s\n", game_state->target_hexadecimal);
    for (int i = 0; i < game_state->num_players; i++) {
        printf("%s: %d points\n", game_state->players[i].name, game_state->players[i].score);
    }
}

// Function to play the game
void play_game(game_state_t *game_state) {
    // Get the target hexadecimal number from the user
    char target_hexadecimal[MAX_DIGITS + 1];
    printf("Enter the target hexadecimal number: ");
    scanf("%s", target_hexadecimal);

    // Check if the target hexadecimal number is valid
    if (!is_valid_hexadecimal(target_hexadecimal)) {
        printf("Invalid hexadecimal number\n");
        return;
    }

    // Set the target hexadecimal number in the game state
    set_target_hexadecimal(game_state, target_hexadecimal);

    // Set the current player to the first player
    set_current_player(game_state, 0);

    // While the game is not over
    while (1) {
        // Get the guess from the current player
        char guess[MAX_DIGITS + 1];
        printf("%s, enter your guess: ", game_state->players[game_state->current_player].name);
        scanf("%s", guess);

        // Check if the guess is correct
        if (is_correct_guess(guess, game_state->target_hexadecimal)) {
            // If the guess is correct, update the score of the current player and print a message
            update_score(&game_state->players[game_state->current_player], 1);
            printf("%s guessed correctly!\n", game_state->players[game_state->current_player].name);

            // Check if the game is over
            int all_players_guessed = 1;
            for (int i = 0; i < game_state->num_players; i++) {
                if (game_state->players[i].score == 0) {
                    all_players_guessed = 0;
                }
            }
            if (all_players_guessed) {
                break;
            }

            // Set the current player to the next player
            set_current_player(game_state, (game_state->current_player + 1) % game_state->num_players);
        } else {
            // If the guess is incorrect, print a message
            printf("Incorrect guess!\n");
        }
    }

    // Print the final scores of the players
    for (int i = 0; i < game_state->num_players; i++) {
        printf("%s: %d points\n", game_state->players[i].name, game_state->players[i].score);
    }
}

int main() {
    // Initialize the game state
    game_state_t game_state;
    init_game_state(&game_state);

    // Add players to the game
    add_player(&game_state, "Player 1");
    add_player(&game_state, "Player 2");
    add_player(&game_state, "Player 3");
    add_player(&game_state, "Player 4");

    // Play the game
    play_game(&game_state);

    return 0;
}