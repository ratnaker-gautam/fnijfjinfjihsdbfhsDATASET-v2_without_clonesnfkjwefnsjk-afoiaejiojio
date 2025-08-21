//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_TIME_TRAVELERS 5
#define MAX_TIME_PERIODS 10

typedef struct {
    int id;
    int x;
    int y;
    int time_period;
} player_t;

typedef struct {
    int id;
    int x;
    int y;
    int time_period;
    int target_time_period;
    int time_travel_cooldown;
} time_traveler_t;

player_t players[MAX_PLAYERS];
time_traveler_t time_travelers[MAX_TIME_TRAVELERS];
int time_periods[MAX_TIME_PERIODS];

pthread_mutex_t players_mutex;
pthread_mutex_t time_travelers_mutex;
pthread_mutex_t time_periods_mutex;

void* player_thread(void* arg) {
    player_t* player = (player_t*)arg;

    while (1) {
        // Lock the players mutex
        pthread_mutex_lock(&players_mutex);

        // Move the player
        player->x++;
        player->y++;

        // Unlock the players mutex
        pthread_mutex_unlock(&players_mutex);

        // Sleep for a bit
        sleep(1);
    }

    return NULL;
}

void* time_traveler_thread(void* arg) {
    time_traveler_t* time_traveler = (time_traveler_t*)arg;

    while (1) {
        // Lock the time travelers mutex
        pthread_mutex_lock(&time_travelers_mutex);

        // Check if the time traveler is in cooldown
        if (time_traveler->time_travel_cooldown > 0) {
            // Decrement the time travel cooldown
            time_traveler->time_travel_cooldown--;

            // Unlock the time travelers mutex
            pthread_mutex_unlock(&time_travelers_mutex);

            // Sleep for a bit
            sleep(1);

            // Continue to the next iteration of the loop
            continue;
        }

        // Lock the time periods mutex
        pthread_mutex_lock(&time_periods_mutex);

        // Check if the target time period is valid
        if (time_traveler->target_time_period < 0 || time_traveler->target_time_period >= MAX_TIME_PERIODS) {
            // Unlock the time periods mutex
            pthread_mutex_unlock(&time_periods_mutex);

            // Continue to the next iteration of the loop
            continue;
        }

        // Check if the target time period is empty
        if (time_periods[time_traveler->target_time_period] == 0) {
            // Unlock the time periods mutex
            pthread_mutex_unlock(&time_periods_mutex);

            // Continue to the next iteration of the loop
            continue;
        }

        // Move the time traveler to the target time period
        time_traveler->time_period = time_traveler->target_time_period;

        // Reset the time travel cooldown
        time_traveler->time_travel_cooldown = 10;

        // Unlock the time travelers mutex
        pthread_mutex_unlock(&time_travelers_mutex);

        // Unlock the time periods mutex
        pthread_mutex_unlock(&time_periods_mutex);

        // Sleep for a bit
        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i;
        players[i].x = 0;
        players[i].y = 0;
        players[i].time_period = 0;
    }

    // Initialize the time travelers
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        time_travelers[i].id = i;
        time_travelers[i].x = 0;
        time_travelers[i].y = 0;
        time_travelers[i].time_period = 0;
        time_travelers[i].target_time_period = 0;
        time_travelers[i].time_travel_cooldown = 0;
    }

    // Initialize the time periods
    for (int i = 0; i < MAX_TIME_PERIODS; i++) {
        time_periods[i] = 0;
    }

    // Initialize the mutexes
    pthread_mutex_init(&players_mutex, NULL);
    pthread_mutex_init(&time_travelers_mutex, NULL);
    pthread_mutex_init(&time_periods_mutex, NULL);

    // Create the player threads
    pthread_t player_threads[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, &players[i]);
    }

    // Create the time traveler threads
    pthread_t time_traveler_threads[MAX_TIME_TRAVELERS];
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        pthread_create(&time_traveler_threads[i], NULL, time_traveler_thread, &time_travelers[i]);
    }

    // Join the player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Join the time traveler threads
    for (int i = 0; i < MAX_TIME_TRAVELERS; i++) {
        pthread_join(time_traveler_threads[i], NULL);
    }

    // Destroy the mutexes
    pthread_mutex_destroy(&players_mutex);
    pthread_mutex_destroy(&time_travelers_mutex);
    pthread_mutex_destroy(&time_periods_mutex);

    return 0;
}