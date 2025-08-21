//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define TEMPERATURE_THRESHOLD 75
#define CHECK_INTERVAL 5

/* Structure to hold player data */
typedef struct {
    int player_id;
    pthread_mutex_t* lock;
    int temperature;
    int active;
} Player;

/* Function prototypes */
void* monitor_temperature(void* arg);
void display_status(Player* players, int size);

int main() {
    pthread_t threads[MAX_PLAYERS];
    Player players[MAX_PLAYERS];
    pthread_mutex_t lock;
    int i;

    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Initialize players
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].temperature = 0;
        players[i].active = 1;
        players[i].lock = &lock;
        pthread_create(&threads[i], NULL, monitor_temperature, &players[i]);
    }

    // Simulation loop
    while (1) {
        sleep(CHECK_INTERVAL);
        display_status(players, MAX_PLAYERS);
    }

    // Cleanup - Join threads and destroy mutex
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].active = 0; // Stop the player thread
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&lock);

    return 0;
}

/* Function to monitor temperature for a player */
void* monitor_temperature(void* arg) {
    Player* player = (Player*) arg;
    
    while (player->active) {
        // Simulate temperature reading (randomize between 60 and 100)
        pthread_mutex_lock(player->lock);
        player->temperature = rand() % 41 + 60; // 60 to 100
        pthread_mutex_unlock(player->lock);
        
        sleep(CHECK_INTERVAL);
    }
    
    return NULL;
}

/* Function to display the status of all players */
void display_status(Player* players, int size) {
    pthread_mutex_lock(players[0].lock); // Locking for reading display status
    printf("Current Temperature Status:\n");
    for (int i = 0; i < size; i++) {
        printf("Player %d: Temperature = %d°C\n", players[i].player_id, players[i].temperature);
        
        if (players[i].temperature >= TEMPERATURE_THRESHOLD) {
            printf("Alert: Player %d has crossed the temperature threshold!\n", players[i].player_id);
        }
    }
    printf("----------------------------\n");
    pthread_mutex_unlock(players[0].lock);
}