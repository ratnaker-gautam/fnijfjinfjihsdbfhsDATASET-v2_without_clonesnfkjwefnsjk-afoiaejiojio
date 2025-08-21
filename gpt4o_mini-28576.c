//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int position;
} Player;

Player players[MAX_PLAYERS];
int numPlayers = 0;
pthread_mutex_t lock;

void *playerActions(void *arg) {
    Player *player = (Player *)arg;
    while (player->health > 0) {
        sleep(1);
        int action = rand() % 2; // 0 for explore, 1 for attack
        if (action == 0) {
            player->position += (rand() % 10 + 1);
            printf("%s explored the solar system and moved to position %d.\n", player->name, player->position);
        } else {
            int targetIndex = rand() % numPlayers;
            if (targetIndex != (player - players)) {
                printf("%s attacks %s!\n", player->name, players[targetIndex].name);
                pthread_mutex_lock(&lock);
                players[targetIndex].health -= 10;
                printf("%s's health is now %d.\n", players[targetIndex].name, players[targetIndex].health);
                pthread_mutex_unlock(&lock);
            }
        }
    }
    printf("%s has perished in the solar system!\n", player->name);
    return NULL;
}

void addPlayer(const char *name) {
    if (numPlayers < MAX_PLAYERS) {
        strncpy(players[numPlayers].name, name, MAX_NAME_LENGTH);
        players[numPlayers].health = 100;
        players[numPlayers].position = 0;
        numPlayers++;
    } else {
        printf("Maximum players reached!\n");
    }
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    char playerName[30];

    pthread_mutex_init(&lock, NULL);
    srand(time(NULL)); // Seed for randomness

    // Adding players
    while (numPlayers < MAX_PLAYERS) {
        printf("Enter player name (or type 'exit' to start): ");
        fgets(playerName, sizeof(playerName), stdin);
        playerName[strcspn(playerName, "\n")] = 0; // Remove newline

        if (strcmp(playerName, "exit") == 0) {
            break;
        }
        addPlayer(playerName);
    }

    // Start player threads
    for (int i = 0; i < numPlayers; i++) {
        pthread_create(&threads[i], NULL, playerActions, (void *)&players[i]);
    }

    // Join threads
    for (int i = 0; i < numPlayers; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("Game Over!\n");
    return 0;
}