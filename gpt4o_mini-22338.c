//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MSG_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

void sanitizeString(char* str) {
    // Iterate through each character and sanitize
    char sanitized[MAX_NAME_LENGTH] = {0};
    int index = 0;
    for (int i = 0; str[i] != '\0' && i < MAX_NAME_LENGTH - 1; i++) {
        if (isalnum(str[i]) || isspace(str[i])) {
            sanitized[index++] = str[i];
        }
    }
    sanitized[index] = '\0';
    strcpy(str, sanitized);
}

void getPlayerInput(Player* player) {
    printf("Enter player name: ");
    fgets(player->name, MAX_NAME_LENGTH, stdin);
    // Remove new line character
    player->name[strcspn(player->name, "\n")] = '\0';

    // Sanitize player name
    sanitizeString(player->name);
    
    // Set initial score to 0
    player->score = 0;
}

void broadcastMessage(Player players[], int numPlayers) {
    char message[MAX_MSG_LENGTH];

    printf("Enter message to broadcast: ");
    fgets(message, MAX_MSG_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character

    // Sanitize message
    sanitizeString(message);

    // Broadcast to all players
    for (int i = 0; i < numPlayers; i++) {
        printf("%s received message: %s\n", players[i].name, message);
    }
}

void displayScores(Player players[], int numPlayers) {
    printf("\n=== Player Scores ===\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
    printf("======================\n");
}

int main() {
    Player players[MAX_PLAYERS];
    int numPlayers = 0;
    char option;

    while (numPlayers < MAX_PLAYERS) {
        printf("Do you want to add a new player? (y/n): ");
        option = getchar();
        while (getchar() != '\n'); // clear input buffer
        
        if (option == 'y' || option == 'Y') {
            getPlayerInput(&players[numPlayers]);
            numPlayers++;
        } else if (option == 'n' || option == 'N') {
            break;
        } else {
            printf("Invalid option. Please enter 'y' or 'n'.\n");
        }
    }

    while (true) {
        printf("\nOptions:\n");
        printf("1. Broadcast Message\n");
        printf("2. Display Scores\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        option = getchar();
        while (getchar() != '\n'); // clear input buffer

        switch (option) {
            case '1':
                broadcastMessage(players, numPlayers);
                break;
            case '2':
                displayScores(players, numPlayers);
                break;
            case '3':
                printf("Exiting the game. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}