//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_METADATA_LENGTH 256

typedef struct {
    int player_id;
    char metadata[MAX_METADATA_LENGTH];
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t mutex;

void *modify_metadata(void *arg) {
    Player *player = (Player *)arg;
    // Randomly generate some metadata updates
    char new_metadata[MAX_METADATA_LENGTH];
    snprintf(new_metadata, sizeof(new_metadata), "Player %d metadata updated at %ld", player->player_id, time(NULL));

    // Lock the mutex to safely modify the player's metadata
    pthread_mutex_lock(&mutex);
    strncpy(player->metadata, new_metadata, MAX_METADATA_LENGTH);
    printf("Thread: Player %d has updated their metadata.\n", player->player_id);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *print_metadata(void *arg) {
    while (1) {
        // Lock the mutex to safely read the metadata of all players
        pthread_mutex_lock(&mutex);
        printf("\nCurrent Metadata:\n");
        for (int i = 0; i < MAX_PLAYERS; i++) {
            printf("Player %d: %s\n", players[i].player_id, players[i].metadata);
        }
        pthread_mutex_unlock(&mutex);
        sleep(2); // Print every 2 seconds
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_t printer_thread;
    pthread_mutex_init(&mutex, NULL);
    
    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        snprintf(players[i].metadata, sizeof(players[i].metadata), "Initial metadata for player %d", i + 1);
    }

    // Create threads to modify player metadata
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, modify_metadata, (void *)&players[i]);
    }
    
    // Create a thread to print metadata
    pthread_create(&printer_thread, NULL, print_metadata, NULL);

    // Join the threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Detach the printer thread to continue running
    pthread_detach(printer_thread);

    // Wait for a while to see some updates
    sleep(10);

    // Clean up
    pthread_mutex_destroy(&mutex);
    printf("Exiting program.\n");
    return 0;
}