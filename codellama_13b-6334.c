//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: irregular
/*
 * Unique C Table Game example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAX_ROUNDS 10
#define MAX_NAME_LEN 20

// Structure to store player information
typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Player;

// Function to shuffle the players
void shufflePlayers(Player *players, int numPlayers) {
    int i, j, temp;
    for (i = 0; i < numPlayers; i++) {
        j = rand() % numPlayers;
        temp = players[i].score;
        players[i].score = players[j].score;
        players[j].score = temp;
    }
}

// Function to print the table
void printTable(Player *players, int numPlayers) {
    int i;
    printf("    ");
    for (i = 0; i < numPlayers; i++) {
        printf("%s  ", players[i].name);
    }
    printf("\n");
    for (i = 0; i < numPlayers; i++) {
        printf("%s  ", players[i].name);
        printf("%d  ", players[i].score);
    }
    printf("\n");
}

// Function to play the game
void playGame(Player *players, int numPlayers) {
    int i, j, rounds, round, score;
    char choice;

    // Shuffle the players
    shufflePlayers(players, numPlayers);

    // Set the number of rounds
    rounds = MAX_ROUNDS;

    // Play the game
    for (round = 0; round < rounds; round++) {
        // Print the table
        printTable(players, numPlayers);

        // Ask for input
        printf("Enter the letter of the player you want to play: ");
        scanf("%c", &choice);

        // Get the index of the player
        for (i = 0; i < numPlayers; i++) {
            if (choice == players[i].name[0]) {
                break;
            }
        }

        // Check if the player exists
        if (i == numPlayers) {
            printf("Invalid player.\n");
            continue;
        }

        // Get the score of the player
        score = players[i].score;

        // Update the score
        if (score == 1) {
            score = 20;
        } else {
            score--;
        }

        // Update the player's score
        players[i].score = score;

        // Shuffle the players
        shufflePlayers(players, numPlayers);
    }

    // Print the final table
    printTable(players, numPlayers);
}

int main() {
    // Initialize the players
    Player players[MAX_PLAYERS] = {
        {"Alice", 20},
        {"Bob", 20},
        {"Charlie", 20},
        {"David", 20},
        {"Eve", 20}
    };

    // Play the game
    playGame(players, MAX_PLAYERS);

    return 0;
}