//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10
#define DATE_STRING_SIZE 100

typedef struct {
    char name[50];
    char dateInput[DATE_STRING_SIZE];
    time_t timestamp;
} Player;

void convertDateToTimestamp(char *dateStr, time_t *timestamp) {
    struct tm tm;
    strptime(dateStr, "%Y-%m-%d", &tm); // Format: YYYY-MM-DD
    *timestamp = mktime(&tm);
}

void displayPlayerData(Player players[], int playerCount) {
    printf("\nPlayer Data:\n");
    for (int i = 0; i < playerCount; i++) {
        printf("Player: %s, Date Input: %s, Timestamp: %ld\n",
               players[i].name, players[i].dateInput, players[i].timestamp);
    }
}

void playGame() {
    Player players[MAX_PLAYERS];
    int playerCount = 0;

    while (playerCount < MAX_PLAYERS) {
        printf("\nEnter player name (or type 'exit' to finish): ");
        char playerName[50];
        fgets(playerName, sizeof(playerName), stdin);
        playerName[strcspn(playerName, "\n")] = 0; // Remove newline

        if (strcmp(playerName, "exit") == 0) {
            break; // Finish input if 'exit' is entered
        }

        printf("Enter date (YYYY-MM-DD): ");
        char dateInput[DATE_STRING_SIZE];
        fgets(dateInput, sizeof(dateInput), stdin);
        dateInput[strcspn(dateInput, "\n")] = 0; // Remove newline

        // Store player data
        strcpy(players[playerCount].name, playerName);
        strcpy(players[playerCount].dateInput, dateInput);
        
        // Convert date to timestamp
        convertDateToTimestamp(dateInput, &players[playerCount].timestamp);
        
        playerCount++;
    }

    displayPlayerData(players, playerCount);
}

int main() {
    printf("Welcome to the Multiplayer Date Converter Game!\n");
    printf("You can add up to %d players. Each player can provide a date.\n", MAX_PLAYERS);
    playGame();
    
    printf("Thanks for playing! Exiting the game.\n");
    return 0;
}