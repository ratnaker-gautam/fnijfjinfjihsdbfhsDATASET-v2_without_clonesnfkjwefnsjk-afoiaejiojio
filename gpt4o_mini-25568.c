//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLAYERS 5
#define MAX_TEMP 100
#define MIN_TEMP -20
#define NUM_READINGS 20

typedef struct {
    int player_id;
    float temperature[NUM_READINGS];
    pthread_mutex_t lock;
} Player;

void* monitor_temperature(void* arg) {
    Player* player = (Player*)arg;
    srand(time(NULL) + player->player_id); // Seed random number generator

    for (int i = 0; i < NUM_READINGS; ++i) {
        // Simulating temperature reading
        pthread_mutex_lock(&player->lock);
        player->temperature[i] = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        printf("Player %d: Temperature Reading %d: %.2f\n", player->player_id, i + 1, player->temperature[i]);
        pthread_mutex_unlock(&player->lock);
        usleep(100000); // sleep for 100ms
    }
    
    return NULL;
}

void display_results(Player players[]) {
    printf("\nTemperature Readings Summary:\n");
    for (int i = 0; i < NUM_PLAYERS; ++i) {
        pthread_mutex_lock(&players[i].lock);
        printf("Player %d Readings:\n", players[i].player_id);
        for (int j = 0; j < NUM_READINGS; ++j) {
            printf("  Reading %d: %.2f\n", j + 1, players[i].temperature[j]);
        }
        pthread_mutex_unlock(&players[i].lock);
        printf("\n");
    }
}

int main() {
    pthread_t threads[NUM_PLAYERS];
    Player players[NUM_PLAYERS];

    // Initialize mutex for each player
    for (int i = 0; i < NUM_PLAYERS; ++i) {
        players[i].player_id = i;
        pthread_mutex_init(&players[i].lock, NULL);
    }

    // Create threads for each player to monitor temperature
    for (int i = 0; i < NUM_PLAYERS; ++i) {
        if (pthread_create(&threads[i], NULL, monitor_temperature, (void*)&players[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", i);
            return 1;
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_PLAYERS; ++i) {
        pthread_join(threads[i], NULL);
    }

    // Display results
    display_results(players);

    // Clean up mutex
    for (int i = 0; i < NUM_PLAYERS; ++i) {
        pthread_mutex_destroy(&players[i].lock);
    }

    return 0;
}