//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define NUM_THREADS 4
#define VAULT_SIZE 256
#define PASSCODE_LENGTH 16
#define MAX_TRIES 1000
#define TIMEOUT 2

// Vault structure representing a digital vault
typedef struct {
    char passcode[PASSCODE_LENGTH];
    int locked;
} Vault;

// Thread arguments
typedef struct {
    Vault *vault;
    char *attempts;
    int thread_id;
} ThreadArgs;

// Function to generate a random passcode
void generate_passcode(char *passcode) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < PASSCODE_LENGTH - 1; i++) {
        passcode[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    passcode[PASSCODE_LENGTH - 1] = '\0';
}

// Function to perform a hack attempt
void *hack_attempt(void *args) {
    ThreadArgs *targs = (ThreadArgs *)args;
    Vault *vault = targs->vault;
    char *attempts = targs->attempts;
    
    srand(time(NULL) ^ (pthread_self() << 16));

    for (int tries = 0; tries < MAX_TRIES; tries++) {
        if (vault->locked == 0) {
            printf("Thread %d: Vault already opened!\n", targs->thread_id);
            pthread_exit(NULL);
        }

        // Generate a random passcode attempt
        char attempt[PASSCODE_LENGTH];
        generate_passcode(attempt);

        // Simulate the time taken to attempt a hack
        sleep(TIMEOUT);

        // Check if the generated attempt matches the vault's passcode
        if (strcmp(attempt, vault->passcode) == 0) {
            vault->locked = 0; // Unlock the vault
            printf("Thread %d: Successful hack! Passcode: %s\n", targs->thread_id, attempt);
            pthread_exit(NULL);
        } else {
            // Log the attempt
            snprintf(attempts + (tries * PASSCODE_LENGTH), PASSCODE_LENGTH, "%s\n", attempt);
        }
    }

    printf("Thread %d: Max attempts reached. Failing...\n", targs->thread_id);
    pthread_exit(NULL);
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the vault with a passcode
    Vault vault;
    generate_passcode(vault.passcode);
    vault.locked = 1; // Vault is locked

    printf("Cyber Heist Simulation\n");
    printf("Vault Passcode: %s\n", vault.passcode);

    // Allocate memory for attempts logging
    char *attempts = malloc(MAX_TRIES * PASSCODE_LENGTH);
    if (attempts == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Create threads for hacking attempts
    pthread_t threads[NUM_THREADS];
    ThreadArgs thread_args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].vault = &vault;
        thread_args[i].attempts = attempts;
        thread_args[i].thread_id = i + 1;
        pthread_create(&threads[i], NULL, hack_attempt, &thread_args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Log all attempts made
    printf("\nAttempt Log:\n%s", attempts);

    // Clean up
    free(attempts);
    return 0;
}