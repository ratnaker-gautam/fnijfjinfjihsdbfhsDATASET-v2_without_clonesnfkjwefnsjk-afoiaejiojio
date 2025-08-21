//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Player data structure
typedef struct {
    char name[32];
    int score;
    int cpu_usage;
} player_t;

// Global variables
player_t players[4];
int num_players = 4;

// Mutex to protect shared data
pthread_mutex_t mutex;

// Thread function to simulate CPU usage
void *simulate_cpu_usage(void *arg) {
    player_t *player = (player_t *)arg;

    // Simulate CPU usage by sleeping for a random amount of time
    while (1) {
        int sleep_time = rand() % 1000;
        usleep(sleep_time * 1000);

        // Update player's CPU usage
        pthread_mutex_lock(&mutex);
        player->cpu_usage = rand() % 100;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize players
    for (int i = 0; i < num_players; i++) {
        sprintf(players[i].name, "Player %d", i);
        players[i].score = 0;
        players[i].cpu_usage = 0;
    }

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads to simulate CPU usage
    pthread_t threads[num_players];
    for (int i = 0; i < num_players; i++) {
        pthread_create(&threads[i], NULL, simulate_cpu_usage, &players[i]);
    }

    // Main game loop
    while (1) {
        // Print player data
        printf("-------------------------------------\n");
        printf("Name\tScore\tCPU Usage\n");
        for (int i = 0; i < num_players; i++) {
            printf("%s\t%d\t%d%%\n", players[i].name, players[i].score, players[i].cpu_usage);
        }
        printf("-------------------------------------\n");

        // Sleep for 1 second
        sleep(1);
    }

    // Join threads
    for (int i = 0; i < num_players; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}