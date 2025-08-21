//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MAX_PRIMES 100

pthread_mutex_t mutex;
int primes[MAX_PRIMES];
int prime_count = 0;

bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i*i <= num; i++) {
        if (num % i == 0)
            return false;
    }
    return true;
}

void* prime_generator(void* arg) {
    int player_id = *((int*)arg);
    int current_number = 2;

    while (prime_count < MAX_PRIMES) {
        pthread_mutex_lock(&mutex); // Locking the resource
        if (is_prime(current_number)) {
            if (prime_count < MAX_PRIMES) {
                primes[prime_count] = current_number;
                printf("Player %d found prime: %d (Total primes: %d)\n", player_id, current_number, prime_count + 1);
                prime_count++;
            }
        }
        pthread_mutex_unlock(&mutex); // Unlocking the resource
        current_number++;
        usleep(100000); // Simulating some delay for demonstration
    }
    return NULL;
}

int main() {
    pthread_t players[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];

    pthread_mutex_init(&mutex, NULL);

    // Creating player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i + 1;
        if (pthread_create(&players[i], NULL, prime_generator, (void*)&player_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Waiting for all players to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Print all generated primes
    printf("Generated primes:\n");
    for (int i = 0; i < prime_count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    // Clean up the mutex
    pthread_mutex_destroy(&mutex);
    return 0;
}