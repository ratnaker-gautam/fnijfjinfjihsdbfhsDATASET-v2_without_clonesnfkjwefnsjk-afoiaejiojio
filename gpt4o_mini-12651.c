//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MAX_NAME_LENGTH 50
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int playerId;
    char message[MAX_MESSAGE_LENGTH];
} Player;

Player players[MAX_PLAYERS];
int playerCount = 0;
pthread_mutex_t lock;

void* playerThread(void* arg) {
    Player* player = (Player*)arg;

    while (1) {
        // Simulate a player sending a message
        snprintf(player->message, MAX_MESSAGE_LENGTH, "%s says: Hello from player %d!", player->name, player->playerId);
        
        pthread_mutex_lock(&lock);
        printf("%s\n", player->message);
        pthread_mutex_unlock(&lock);

        sleep(rand() % 3 + 1); // Random interval between messages
    }

    return NULL;
}

void addPlayer(const char* playerName) {
    pthread_mutex_lock(&lock);
    if (playerCount < MAX_PLAYERS) {
        strncpy(players[playerCount].name, playerName, MAX_NAME_LENGTH);
        players[playerCount].playerId = playerCount + 1;
        playerCount++;
        pthread_mutex_unlock(&lock);
    } else {
        printf("Cannot add more players. Max player limit reached.\n");
        pthread_mutex_unlock(&lock);
    }
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    char playerName[MAX_NAME_LENGTH];

    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Adding players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for player %d: ", i + 1);
        fgets(playerName, MAX_NAME_LENGTH, stdin);

        // Remove newline character from playerName
        playerName[strcspn(playerName, "\n")] = 0;
        
        addPlayer(playerName);

        if (playerCount > 0) {
            pthread_create(&threads[i], NULL, playerThread, (void*)&players[i]);
        }
    }

    // Main game loop
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&lock);
    return 0;
}