//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LENGTH 20

void sanitizeInput(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_NAME_LENGTH - 1; i++) {
        if (isalnum(input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

void displayPlayerNames(char playerNames[MAX_PLAYERS][MAX_NAME_LENGTH], int playerCount) {
    printf("\n--- Player Names ---\n");
    for (int i = 0; i < playerCount; i++) {
        printf("Player %d: %s\n", i + 1, playerNames[i]);
    }
}

int main() {
    char playerNames[MAX_PLAYERS][MAX_NAME_LENGTH];
    char input[MAX_NAME_LENGTH];
    int playerCount = 0;

    printf("Welcome to the Multiplayer Input Sanitizer Game!\n");
    printf("You can enter up to %d player names. Special characters are not allowed.\n", MAX_PLAYERS);

    while (playerCount < MAX_PLAYERS) {
        printf("Enter name for Player %d (or type 'exit' to finish): ", playerCount + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Sanitize user input
        char sanitized[MAX_NAME_LENGTH];
        sanitizeInput(input, sanitized);

        // Check if the sanitized name is empty
        if (strlen(sanitized) == 0) {
            printf("Invalid input! No alphanumeric characters entered.\n");
            continue;
        }

        // Check for duplicate names
        int isDuplicate = 0;
        for (int i = 0; i < playerCount; i++) {
            if (strcmp(playerNames[i], sanitized) == 0) {
                isDuplicate = 1;
                break;
            }
        }

        if (isDuplicate) {
            printf("Duplicate name! Please choose a different name.\n");
            continue;
        }

        // Store sanitized name
        strncpy(playerNames[playerCount], sanitized, MAX_NAME_LENGTH);
        playerCount++;
        printf("Player %d name accepted: %s\n", playerCount, sanitized);
    }

    displayPlayerNames(playerNames, playerCount);

    printf("Thank you for playing the Multiplayer Input Sanitizer Game!\n");
    return 0;
}