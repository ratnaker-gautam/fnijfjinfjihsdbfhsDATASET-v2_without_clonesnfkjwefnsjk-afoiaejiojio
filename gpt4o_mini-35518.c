//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 5
#define TARGET_RANGE 2 // range for temperature acceptance

typedef struct {
    int player_id;
    int desired_temperature;
    int current_temperature;
    int points;
    pthread_mutex_t lock;
} Player;

Player players[MAX_PLAYERS];
pthread_t threads[MAX_PLAYERS];

void *temperature_monitor(void *arg) {
    Player *player = (Player *)arg;
    while (1) {
        pthread_mutex_lock(&player->lock);
        // Simulate the current temperature
        player->current_temperature = player->desired_temperature + (rand() % (TARGET_RANGE * 2 + 1)) - TARGET_RANGE;
        
        printf("Player %d: Desired Temp: %d, Current Temp: %d\n", player->player_id, 
               player->desired_temperature, player->current_temperature);

        // Calculate points based on how close the current temperature is to the desired temperature
        if (abs(player->current_temperature - player->desired_temperature) <= TARGET_RANGE) {
            player->points++;
        }
        
        printf("Player %d: Points: %d\n", player->player_id, player->points);
        pthread_mutex_unlock(&player->lock);
        
        sleep(1); // Update every second
    }
    return NULL;
}

void *player_input(void *arg) {
    Player *player = (Player *)arg;
    int new_temp;
    
    while (1) {
        printf("Player %d: Enter desired temperature (or -1 to exit): ", player->player_id);
        if (scanf("%d", &new_temp) != 1) {
            fprintf(stderr, "Invalid input! Exiting...\n");
            break;
        }

        if (new_temp == -1) {
            printf("Player %d has exited.\n", player->player_id);
            break;
        }

        pthread_mutex_lock(&player->lock);
        player->desired_temperature = new_temp;
        pthread_mutex_unlock(&player->lock);
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize player data
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].desired_temperature = 20; // Default temperature
        players[i].current_temperature = 20; // Initial temperature
        players[i].points = 0;
        pthread_mutex_init(&players[i].lock, NULL);
    }

    // Create monitor and input threads for each player
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, temperature_monitor, (void *)&players[i]);
        pthread_create(&threads[i], NULL, player_input, (void *)&players[i]);
    }

    // Wait for all threads to finish (they won't in this case)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_mutex_destroy(&players[i].lock);
    }

    return 0;
}