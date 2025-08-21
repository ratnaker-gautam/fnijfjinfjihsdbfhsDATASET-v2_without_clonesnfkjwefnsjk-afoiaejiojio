//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_PLAYERS 4
#define NUM_ROUNDS 5
#define MAX_BENCHMARK 1000000

typedef struct {
    int player_id;
    int score;
} Player;

Player players[NUM_PLAYERS];
pthread_mutex_t mutexes[NUM_PLAYERS];

void* benchmark(void* arg) {
    Player* player = (Player*)arg;
    int total = 0;

    for (int round = 0; round < NUM_ROUNDS; round++) {
        int benchmark_value = rand() % MAX_BENCHMARK;
        clock_t start_time = clock();
        
        // Simulated workload
        for (int i = 0; i < benchmark_value; i++) {
            total += i;
        }
        
        clock_t end_time = clock();
        double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC; // in seconds

        pthread_mutex_lock(&mutexes[player->player_id]);
        player->score += (int)(benchmark_value / time_taken); // Score based on performance
        pthread_mutex_unlock(&mutexes[player->player_id]);

        printf("Player %d - Round %d completed in %.6f seconds with benchmark value %d\n", 
               player->player_id + 1, round + 1, time_taken, benchmark_value);
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Initialize players and mutexes
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_id = i;
        players[i].score = 0;
        pthread_mutex_init(&mutexes[i], NULL);
    }

    pthread_t threads[NUM_PLAYERS];

    // Start benchmarking for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, benchmark, &players[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Summarize scores
    printf("\nFinal Scores:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: %d points\n", players[i].player_id + 1, players[i].score);
    }

    // Clean up mutexes
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_mutex_destroy(&mutexes[i]);
    }

    return 0;
}