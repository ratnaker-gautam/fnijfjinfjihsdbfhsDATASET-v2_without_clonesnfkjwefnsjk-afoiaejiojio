//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the number of players and the maximum CPU usage
#define NUM_PLAYERS 4
#define MAX_CPU_USAGE 100

// Define the player structure
typedef struct {
    int id;
    int cpu_usage;
} player_t;

// Define the shared data structure
typedef struct {
    player_t players[NUM_PLAYERS];
    int current_player;
} shared_data_t;

// Define the mutex
pthread_mutex_t mutex;

// Initialize the shared data
shared_data_t shared_data = {
    .players = {
        { .id = 1, .cpu_usage = 0 },
        { .id = 2, .cpu_usage = 0 },
        { .id = 3, .cpu_usage = 0 },
        { .id = 4, .cpu_usage = 0 },
    },
    .current_player = 0,
};

// Define the player thread function
void *player_thread(void *arg) {
    // Get the player ID
    int player_id = (int)arg;

    // Get the current player
    player_t *current_player = &shared_data.players[shared_data.current_player];

    // Loop forever
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Check if it is the current player's turn
        if (current_player->id == player_id) {
            // Increase the CPU usage
            current_player->cpu_usage += 10;

            // Check if the CPU usage is over the maximum
            if (current_player->cpu_usage > MAX_CPU_USAGE) {
                // Reset the CPU usage
                current_player->cpu_usage = 0;

                // Move to the next player
                shared_data.current_player = (shared_data.current_player + 1) % NUM_PLAYERS;
            }
        }

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a while
        usleep(100000);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the player threads
    pthread_t player_threads[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, (void *)i);
    }

    // Join the player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}