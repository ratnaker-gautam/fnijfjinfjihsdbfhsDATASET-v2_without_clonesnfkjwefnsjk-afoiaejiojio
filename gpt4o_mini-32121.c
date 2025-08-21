//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 5
#define NAME_MAX_LENGTH 30

void sanitize_input(char* input, char* sanitized_output) {
    int index = 0;
    for (int i = 0; input[i] != '\0' && index < NAME_MAX_LENGTH - 1; i++) {
        if (isalnum(input[i]) || input[i] == '_' || input[i] == '-') {
            sanitized_output[index] = input[i];
            index++;
        }
    }
    sanitized_output[index] = '\0'; // Null-terminate the sanitized string
}

int main() {
    char players[MAX_PLAYERS][NAME_MAX_LENGTH];
    char input[NAME_MAX_LENGTH * 2]; // buffer for user input
    char sanitized_input[NAME_MAX_LENGTH];
    int player_count = 0;

    printf("Welcome to the Multiplayer Text Game!\n");
    printf("Enter up to %d player names (Type 'exit' to finish):\n", MAX_PLAYERS);

    while (player_count < MAX_PLAYERS) {
        printf("Player %d name: ", player_count + 1);
        fgets(input, sizeof(input), stdin);

        // Remove the newline character from fgets
        input[strcspn(input, "\n")] = 0;

        // Allow exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Sanitize input
        sanitize_input(input, sanitized_input);
        
        // Check if we got a valid name
        if (strlen(sanitized_input) > 0) {
            strcpy(players[player_count], sanitized_input);
            printf("Player %d's valid name: %s\n", player_count + 1, players[player_count]);
            player_count++;
        } else {
            printf("Invalid name, please use alphanumeric characters only.\n");
        }
    }

    printf("\nAll Players Registered:\n");
    for (int i = 0; i < player_count; i++) {
        printf("Player %d: %s\n", i + 1, players[i]);
    }

    // Game starts here (dummy gameplay for illustration)
    printf("\nThe game is about to begin! Players ready?\n");
    for (int round = 1; round <= 3; round++) {
        printf("\nRound %d: Each player, please input 'attack', 'defend', or 'rest'.\n", round);
        for (int i = 0; i < player_count; i++) {
            printf("%s's turn: ", players[i]);
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Clean the input

            // Sanitize and handle game moves
            sanitize_input(input, sanitized_input);
            if (strcmp(sanitized_input, "attack") == 0) {
                printf("%s attacks!\n", players[i]);
            } else if (strcmp(sanitized_input, "defend") == 0) {
                printf("%s defends!\n", players[i]);
            } else if (strcmp(sanitized_input, "rest") == 0) {
                printf("%s takes a rest.\n", players[i]);
            } else {
                printf("Invalid action. Please choose 'attack', 'defend', or 'rest'.\n");
                i--; // Retake turn
            }
        }
    }

    printf("\nGame Over! Thanks for playing!\n");
    return 0;
}