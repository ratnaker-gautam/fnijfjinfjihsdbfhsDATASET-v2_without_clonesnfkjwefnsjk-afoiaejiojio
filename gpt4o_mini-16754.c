//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MESSAGE_LENGTH 256

// Structure to hold player data
typedef struct {
    int player_id;
    char message[MESSAGE_LENGTH];
    char encrypted_message[MESSAGE_LENGTH];
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t lock;

void *send_message(void *arg) {
    Player *player = (Player *)arg;
    printf("Player %d, please enter your message: ", player->player_id);
    fgets(player->message, MESSAGE_LENGTH, stdin);
    player->message[strcspn(player->message, "\n")] = 0; // Remove newline
    
    // Encrypt message using Caesar cipher
    int shift = 3; // Simple shift for encryption
    for (int i = 0; player->message[i] != '\0'; i++) {
        char ch = player->message[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = ((ch - 'a' + shift) % 26) + 'a';
        } else if (ch >= 'A' && ch <= 'Z') {
            ch = ((ch - 'A' + shift) % 26) + 'A';
        }
        player->encrypted_message[i] = ch;
    }
    player->encrypted_message[strlen(player->message)] = '\0'; // Null-terminate

    pthread_mutex_lock(&lock);
    printf("Player %d encrypted message: %s\n", player->player_id, player->encrypted_message);
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);

    printf("Welcome to the Multiplayer Encryption Game!\n");
    int num_players;

    printf("Enter number of players (max %d): ", MAX_PLAYERS);
    scanf("%d%*c", &num_players); // Read number of players and discard newline

    if (num_players < 1 || num_players > MAX_PLAYERS) {
        printf("Invalid number of players. Exiting...\n");
        return 1;
    }

    // Create player threads
    for (int i = 0; i < num_players; i++) {
        players[i].player_id = i + 1;
        pthread_create(&threads[i], NULL, send_message, &players[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_players; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have sent their encrypted messages. Game over!\n");

    pthread_mutex_destroy(&lock);
    return 0;
}