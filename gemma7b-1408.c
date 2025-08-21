//Gemma-7B DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int score;
    int lives;
} Player;

void initializePlayers(Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        players[i].score = 0;
        players[i].lives = 3;
        players[i].name[0] = '\0';
    }
}

int main() {
    Player players[MAX_Players];
    initializePlayers(players, MAX_Players);

    // Game Loop
    while (1) {
        // Roll the Dice
        int roll = rand() % 6 + 1;

        // Check if the player is still alive
        for (int i = 0; i < MAX_Players; i++) {
            if (players[i].lives > 0) {
                // Add the roll to the player's score
                players[i].score += roll;

                // If the player's score is greater than 100, they win
                if (players[i].score > 100) {
                    printf("%s has won the game!\n", players[i].name);
                    players[i].lives = 0;
                }
            }
        }

        // If all players are dead, the game is over
        if (players[0].lives == 0 && players[1].lives == 0 && players[2].lives == 0 && players[3].lives == 0) {
            printf("Game Over!\n");
            break;
        }

        // Display the current score and lives for each player
        for (int i = 0; i < MAX_Players; i++) {
            printf("%s: Score: %d, Lives: %d\n", players[i].name, players[i].score, players[i].lives);
        }

        // Pause the game
        system("pause");
    }

    return 0;
}