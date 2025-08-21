//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLAYERS 3
#define TEMP_RANGE 20 // Temperature range for simulation

typedef struct {
    int player_id;
    float current_temp;
    float target_temp;
    int alert_triggered;
    pthread_mutex_t lock; // Mutex for synchronizing access
} Player;

Player players[NUM_PLAYERS];

void* monitor_temperature(void* arg) {
    Player* player = (Player*)arg;
    
    while (1) {
        pthread_mutex_lock(&player->lock);
        // Simulate a random temperature change
        player->current_temp = rand() % TEMP_RANGE + 15; 
        printf("Player %d: Current Temperature: %.2f\n", player->player_id, player->current_temp);
        
        if (!player->alert_triggered && player->current_temp >= player->target_temp) {
            printf("Player %d Alert! Target temperature reached: %.2f\n", player->player_id, player->current_temp);
            player->alert_triggered = 1; // Set alert triggered to true
        }

        pthread_mutex_unlock(&player->lock);
        sleep(2); // Sleep for a moment before checking again
    }
    return NULL;
}

void* set_target_temperature(void* arg) {
    Player* player = (Player*)arg;
    
    // Setting a random target temperature; can be modified by players
    float target_temp = rand() % TEMP_RANGE + 20; // Target between 20 and 40
    pthread_mutex_lock(&player->lock);
    player->target_temp = target_temp;
    printf("Player %d set target temperature to: %.2f\n", player->player_id, player->target_temp);
    pthread_mutex_unlock(&player->lock);
    
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t threads[NUM_PLAYERS];
    pthread_mutex_t locks[NUM_PLAYERS];

    // Initialize player structures and mutexes
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].current_temp = 0.0;
        players[i].target_temp = 0.0;
        players[i].alert_triggered = 0;
        pthread_mutex_init(&locks[i], NULL);
        players[i].lock = locks[i];
    }

    // Create threads for monitoring temperature
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, monitor_temperature, (void*)&players[i]);
        pthread_create(&threads[i], NULL, set_target_temperature, (void*)&players[i]);
    }

    // Join threads (this won't end as the loop runs infinitely)
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i * 2], NULL); // Monitor threads
        pthread_join(threads[i * 2 + 1], NULL); // Set target threads
    }

    // Cleanup (not reached in this case)
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_mutex_destroy(&locks[i]);
    }

    return 0;
}