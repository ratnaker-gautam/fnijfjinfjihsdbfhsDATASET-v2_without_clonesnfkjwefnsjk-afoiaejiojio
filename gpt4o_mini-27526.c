//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLAYERS 3
#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0
#define UPDATE_INTERVAL 2 // seconds

float currentTemperatures[NUM_PLAYERS];
pthread_mutex_t lock;

void* monitorTemperature(void* playerId) {
    int id = *((int*)playerId);

    while (1) {
        pthread_mutex_lock(&lock);
        
        // Simulate temperature reading
        currentTemperatures[id] = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
        printf("Player %d: Current Temperature: %.2f°C\n", id+1, currentTemperatures[id]);
        
        if (currentTemperatures[id] > 75.0) {
            printf("Player %d: Warning! High Temperature! (%.2f°C)\n", id+1, currentTemperatures[id]);
        } else if (currentTemperatures[id] < 15.0) {
            printf("Player %d: Warning! Low Temperature! (%.2f°C)\n", id+1, currentTemperatures[id]);
        }
        
        pthread_mutex_unlock(&lock);
        sleep(UPDATE_INTERVAL);
    }
    return NULL;
}

void* playerStatus(void* playerId) {
    int id = *((int*)playerId);
    
    while (1) {
        pthread_mutex_lock(&lock);
        
        printf("Player %d: Checking status...\n", id+1);
        
        // Displaying current temperature with a personalized message
        if (currentTemperatures[id] >= 75.0) {
            printf("Player %d: It’s too hot! Time to cool down! (%.2f°C)\n", id+1, currentTemperatures[id]);
        } else if (currentTemperatures[id] <= 15.0) {
            printf("Player %d: It's freezing! Better bundle up! (%.2f°C)\n", id+1, currentTemperatures[id]);
        } else {
            printf("Player %d: Temperature is just right at (%.2f°C)\n", id+1, currentTemperatures[id]);
        }
        
        pthread_mutex_unlock(&lock);
        sleep(UPDATE_INTERVAL);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_PLAYERS * 2];
    int playerIds[NUM_PLAYERS];
    pthread_mutex_init(&lock, NULL);
    
    // Creating threads for temperature monitoring
    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerIds[i] = i;
        pthread_create(&threads[i], NULL, monitorTemperature, (void*)&playerIds[i]);
    }
    
    // Creating threads for player status reminders
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i + NUM_PLAYERS], NULL, playerStatus, (void*)&playerIds[i]);
    }
    
    // Wait for the threads to finish
    for (int i = 0; i < NUM_PLAYERS * 2; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&lock);
    return 0;
}