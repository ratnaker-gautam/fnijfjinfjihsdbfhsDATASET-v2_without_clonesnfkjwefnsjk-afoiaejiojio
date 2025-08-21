//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LEN 50
#define MAX_FORTUNE_LEN 256

void getFortunes(char fortunes[][MAX_FORTUNE_LEN], int numFortunes) {
    strcpy(fortunes[0], "You will have a great day!");
    strcpy(fortunes[1], "Adventure awaits you.");
    strcpy(fortunes[2], "Fortune favors the bold.");
    strcpy(fortunes[3], "A thrilling time is in your near future.");
    strcpy(fortunes[4], "You will find joy in unexpected places.");
    strcpy(fortunes[5], "Your hard work will pay off soon.");
    strcpy(fortunes[6], "Travel will bring you immense happiness.");
    strcpy(fortunes[7], "New love is on the horizon.");
    strcpy(fortunes[8], "You will overcome your obstacles!");
    strcpy(fortunes[9], "A special surprise is waiting for you.");
}

int main() {
    char playerNames[MAX_PLAYERS][MAX_NAME_LEN];
    char fortunes[10][MAX_FORTUNE_LEN];
    int numPlayers, i;
    
    // Hardcode fortunes.
    getFortunes(fortunes, 10);

    printf("Welcome to the Multiplayer Fortune Teller!\n");
    printf("How many players (up to %d): ", MAX_PLAYERS);
    scanf("%d", &numPlayers);

    if (numPlayers < 1 || numPlayers > MAX_PLAYERS) {
        printf("Invalid number of players. Please restart the game.\n");
        return 1;
    }

    // Clear the newline character remaining after the number input
    while ((getchar()) != '\n');

    // Get player names.
    for (i = 0; i < numPlayers; i++) {
        printf("Enter the name of player %d: ", i + 1);
        fgets(playerNames[i], MAX_NAME_LEN, stdin);
        playerNames[i][strcspn(playerNames[i], "\n")] = 0;  // Removing newline
    }

    // Seed random number generator
    srand(time(NULL));

    // Fortune telling phase
    printf("\nFetching fortunes...\n");
    for (i = 0; i < numPlayers; i++) {
        int randomIndex = rand() % 10;  // Get a random fortune

        // Display the fortune for the player
        printf("%s, your fortune is: %s\n", playerNames[i], fortunes[randomIndex]);
    }

    printf("Thank you for playing the Multiplayer Fortune Teller!\n");

    return 0;
}