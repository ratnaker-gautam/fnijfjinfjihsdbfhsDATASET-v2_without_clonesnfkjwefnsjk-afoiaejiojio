//Gemma-7B DATASET v1.0 Category: Table Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int score;
    int turn;
} Player;

void initializePlayers(Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
        players[i].turn = 0;
    }
}

int main() {
    Player players[MAX_Players];
    initializePlayers(players, MAX_Players);

    // Game loop
    for (int round = 0; round < 10; round++) {
        // Each player's turn
        for (int i = 0; i < MAX_Players; i++) {
            // Roll the dice
            int roll = rand() % 6 + 1;

            // Add the roll to the player's score
            players[i].score += roll;

            // Increment the player's turn
            players[i].turn++;
        }

        // Calculate the winner
        Player winner = players[0];
        for (int i = 1; i < MAX_Players; i++) {
            if (players[i].score > winner.score) {
                winner = players[i];
            }
        }

        // Print the winner
        printf("Winner: %s\n", winner.name);
    }

    return 0;
}