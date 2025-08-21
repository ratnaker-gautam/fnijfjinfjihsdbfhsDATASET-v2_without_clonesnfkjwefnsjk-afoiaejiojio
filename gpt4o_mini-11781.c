//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PLAYERS 2
#define SIMULATION_DURATION 30 // in seconds
#define WEATHER_UPDATE_INTERVAL 5 // in seconds

// Define weather types
typedef enum {
    SUNNY,
    RAINY,
    CLOUDY,
    STORMY
} WeatherType;

// Structure to hold player data
typedef struct {
    int id;
    WeatherType currentWeather;
    int score;
} Player;

// Function to get random weather
WeatherType getRandomWeather() {
    return rand() % 4; // Returns a value from 0 to 3
}

// Function to simulate weather change
void* simulateWeather(void* arg) {
    Player* player = (Player*)arg;

    while (1) {
        player->currentWeather = getRandomWeather();
        printf("Player %d: Weather changed to %d\n", player->id, player->currentWeather);
        sleep(WEATHER_UPDATE_INTERVAL);
    }
    
    return NULL;  // Never reached
}

// Function to update player's score based on the weather
void* updateScore(void* arg) {
    Player* player = (Player*)arg;

    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < SIMULATION_DURATION) {
        switch (player->currentWeather) {
            case SUNNY:
                player->score += 5;
                break;
            case RAINY:
                player->score += 2;
                break;
            case CLOUDY:
                player->score += 3;
                break;
            case STORMY:
                player->score -= 5; // losing points
                break;
        }
        printf("Player %d: Current Score: %d\n", player->id, player->score);
        sleep(1); // Update score every second
    }

    return NULL;  // Never reached
}

int main() {
    pthread_t threads[NUM_PLAYERS * 2];
    Player players[NUM_PLAYERS];

    srand(time(NULL)); // Seed the random number generator

    // Initialize players
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].id = i + 1;
        players[i].currentWeather = getRandomWeather();
        players[i].score = 0;

        // Create threads for each player to simulate weather
        pthread_create(&threads[i * 2], NULL, simulateWeather, (void*)&players[i]);
        pthread_create(&threads[i * 2 + 1], NULL, updateScore, (void*)&players[i]);
    }

    // Wait for threads to finish (they won't, but for safety we join)
    for (int i = 0; i < NUM_PLAYERS * 2; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output final scores
    printf("\nFinal Scores:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: Total Score: %d\n", players[i].id, players[i].score);
    }

    return 0;
}