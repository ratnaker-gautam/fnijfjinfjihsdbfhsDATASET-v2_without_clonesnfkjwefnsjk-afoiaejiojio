//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_USERS 5
#define MAX_PRIME 100

// Structure to hold user data
typedef struct {
    int user_id;
    int min_value;
    int max_value;
} user_data;

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to generate prime numbers
void* generate_primes(void* args) {
    user_data* user = (user_data*) args;
    printf("User %d requested primes from %d to %d:\n", user->user_id, user->min_value, user->max_value);
    for (int num = user->min_value; num <= user->max_value; num++) {
        if (is_prime(num)) {
            printf("User %d found prime: %d\n", user->user_id, num);
            // Simulate processing time
            usleep(100000);
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_USERS];
    user_data users[MAX_USERS];

    // Initialize user requests
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].user_id = i + 1;
        users[i].min_value = (i * 20) + 1; // Different ranges for each user
        users[i].max_value = (i + 1) * 20;
    }

    // Create threads for each user
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_create(&threads[i], NULL, generate_primes, (void*)&users[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All users have completed their requests!\n");

    return 0;
}