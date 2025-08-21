//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_PLAYERS 5

typedef struct {
    int player_id;
    float temperature;
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t temp_mutex;

void* monitor_temperature(void* arg) {
    Player* player = (Player*) arg;
    
    while (true) {
        pthread_mutex_lock(&temp_mutex);
        player->temperature = (float)(rand() % 100); // Simulate temperature reading
        printf("Player %d: Temperature is now %.2f°C\n", player->player_id, player->temperature);
        pthread_mutex_unlock(&temp_mutex);
        sleep(2); // Simulate time delay between temperature checks
    }
    return NULL;
}

void* alert_temperature(void* arg) {
    while (true) {
        pthread_mutex_lock(&temp_mutex);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].temperature > 75.0) {
                printf("ALERT! Player %d has a high temperature of %.2f°C!\n", players[i].player_id, players[i].temperature);
            }
        }
        pthread_mutex_unlock(&temp_mutex);
        sleep(5); // Alert every 5 seconds
    }
    return NULL;
}

int main() {
    pthread_t player_threads[MAX_PLAYERS];
    pthread_t alert_thread;

    srand(time(NULL));
    pthread_mutex_init(&temp_mutex, NULL);

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].temperature = 0.0; // Initial temperature
        pthread_create(&player_threads[i], NULL, monitor_temperature, (void*)&players[i]);
    }

    pthread_create(&alert_thread, NULL, alert_temperature, NULL);
    
    // Join player threads (this will never return because we have an infinite loop in monitor_temperature)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    pthread_join(alert_thread, NULL);
    pthread_mutex_destroy(&temp_mutex);
    return 0;
}