//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 10

// Define the GPS navigation data structure
typedef struct {
    int id;
    char name[32];
    double latitude;
    double longitude;
    int speed;
    int heading;
} gps_data;

// Define the player data structure
typedef struct {
    int id;
    char name[32];
    pthread_t thread;
    gps_data gps;
} player;

// Define the global variables
player players[MAX_PLAYERS];
int num_players = 0;

// Define the mutex lock for the global variables
pthread_mutex_t players_lock;

// Define the function to generate a random GPS data structure
gps_data generate_random_gps_data() {
    gps_data gps;
    gps.id = rand() % 10000;
    sprintf(gps.name, "Player %d", gps.id);
    gps.latitude = (rand() % 900000000) / 100000000.0;
    gps.longitude = (rand() % 1800000000) / 100000000.0;
    gps.speed = rand() % 100;
    gps.heading = rand() % 360;
    return gps;
}

// Define the function to update the GPS data for a player
void update_gps_data(player *p) {
    // Lock the global variables
    pthread_mutex_lock(&players_lock);

    // Generate a random GPS data structure
    p->gps = generate_random_gps_data();

    // Unlock the global variables
    pthread_mutex_unlock(&players_lock);
}

// Define the function to run the player thread
void *player_thread(void *arg) {
    player *p = (player *)arg;

    // Initialize the GPS data for the player
    p->gps = generate_random_gps_data();

    // Loop forever, updating the GPS data for the player
    while (1) {
        // Sleep for a random amount of time
        sleep(rand() % 5);

        // Update the GPS data for the player
        update_gps_data(p);
    }

    return NULL;
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the mutex lock for the global variables
    pthread_mutex_init(&players_lock, NULL);

    // Create the player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i;
        sprintf(players[i].name, "Player %d", i);
        pthread_create(&players[i].thread, NULL, player_thread, &players[i]);
        num_players++;
    }

    // Join the player threads
    for (int i = 0; i < num_players; i++) {
        pthread_join(players[i].thread, NULL);
    }

    // Destroy the mutex lock for the global variables
    pthread_mutex_destroy(&players_lock);

    return 0;
}