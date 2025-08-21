//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 5
#define DATA_SIZE 100
#define NUM_ITERATIONS 10

typedef struct {
    int player_id;
    int data[DATA_SIZE];
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t lock;

void* data_mining(void* arg) {
    Player* player = (Player*)arg;
    int i, sum = 0;
    
    // Simulate data collection
    for (i = 0; i < DATA_SIZE; i++) {
        player->data[i] = rand() % 100;
        sum += player->data[i];
    }
    
    // Print collected data
    printf("Player %d collected data: ", player->player_id);
    for (i = 0; i < DATA_SIZE; i++) {
        printf("%d ", player->data[i]);
    }
    printf("\n");

    pthread_mutex_lock(&lock);
    printf("Player %d sum of collected data: %d\n", player->player_id, sum);
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

void* data_analysis(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("\nConducting data analysis...\n");

        // Calculate averages from players' data
        for (int player_id = 0; player_id < MAX_PLAYERS; player_id++) {
            int sum = 0;
            for (int i = 0; i < DATA_SIZE; i++) {
                sum += players[player_id].data[i];
            }
            double average = (double)sum / DATA_SIZE;
            printf("Player %d average: %.2f\n", players[player_id].player_id, average);
        }
        
        pthread_mutex_unlock(&lock);
        sleep(2); // Sleep to simulate delay in analysis
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[MAX_PLAYERS];
    pthread_t analysis_thread;
    pthread_mutex_init(&lock, NULL);

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        memset(players[i].data, 0, sizeof(players[i].data)); // Initialize data to 0
    }

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, data_mining, (void*)&players[i]);
    }

    // Create analysis thread
    pthread_create(&analysis_thread, NULL, data_analysis, NULL);

    // Wait for player threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Terminate analysis thread
    pthread_cancel(analysis_thread);
    pthread_mutex_destroy(&lock);
    
    printf("Data mining and analysis completed.\n");
    return 0;
}