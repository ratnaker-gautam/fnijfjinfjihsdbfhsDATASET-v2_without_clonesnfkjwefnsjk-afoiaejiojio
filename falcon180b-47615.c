//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LENGTH 16
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

void initializePlayer(Player *player) {
    strcpy(player->name, "Player");
    player->score = 0;
}

void printPlayer(Player player) {
    printf("%s: %d\n", player.name, player.score);
}

int main() {
    char serverMessage[MAX_MESSAGE_LENGTH];
    char playerMessage[MAX_MESSAGE_LENGTH];
    Player players[MAX_PLAYERS];

    int numPlayers = 0;
    int i;

    // Initialize all players
    for (i = 0; i < MAX_PLAYERS; i++) {
        initializePlayer(&players[i]);
    }

    // Main game loop
    while (1) {
        // Receive message from server
        fgets(serverMessage, MAX_MESSAGE_LENGTH, stdin);

        // Parse server message
        if (strncmp(serverMessage, "ADD_PLAYER", 11) == 0) {
            strcpy(players[numPlayers].name, serverMessage + 11);
            numPlayers++;
        } else if (strncmp(serverMessage, "UPDATE_SCORE", 13) == 0) {
            sscanf(serverMessage + 13, "%d", &players[numPlayers - 1].score);
        } else if (strncmp(serverMessage, "PRINT_SCORES", 13) == 0) {
            printf("Scores:\n");
            for (i = 0; i < numPlayers; i++) {
                printPlayer(players[i]);
            }
        }

        // Send message to server
        sprintf(playerMessage, "READY_%d", numPlayers);
        fputs(playerMessage, stdout);
    }

    return 0;
}