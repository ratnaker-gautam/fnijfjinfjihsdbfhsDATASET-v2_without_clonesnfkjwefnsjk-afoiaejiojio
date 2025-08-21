//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 2
#define MESSAGE_LENGTH 256
#define KEY_LENGTH 16

// Structure to hold player data
typedef struct {
    int id;
    char key[KEY_LENGTH];
    char message[MESSAGE_LENGTH];
} Player;

// Function to encrypt the message using a simple XOR operation
void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    for (int i = 0; i < message_length; i++) {
        message[i] ^= key[i % strlen(key)];
    }
}

// Function to simulate player actions
void* player_action(void* arg) {
    Player* player = (Player*)arg;

    // Simulate a delay
    sleep(rand() % 3 + 1);

    // Gather message from the player
    printf("Player %d, enter your message: ", player->id);
    fgets(player->message, MESSAGE_LENGTH, stdin);
    player->message[strcspn(player->message, "\n")] = 0; // Remove newline

    // Encrypt the message
    encrypt(player->message, player->key);

    // Display encrypted message
    printf("Player %d encrypted message: %s\n", player->id, player->message);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[MAX_PLAYERS];
    Player players[MAX_PLAYERS];

    // Initialize player keys
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i + 1;
        snprintf(players[i].key, sizeof(players[i].key), "key%d", players[i].id);
    }

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_create(&threads[i], NULL, player_action, (void*)&players[i])) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for player threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread\n");
            return 2;
        }
    }

    // Display keys used for encryption
    printf("Players and their keys:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d -> Key: %s\n", players[i].id, players[i].key);
    }

    printf("Game Over!\n");
    return 0;
}