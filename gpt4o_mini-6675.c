//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Maximum attempts a thread can make to access the vault
#define MAX_ATTEMPTS 5
#define NUM_THREADS 3

pthread_mutex_t vault_mutex;
pthread_cond_t vault_cond;

int vault_access_count = 0; // How many times the vault has been accessed
int vault_locked = 1; // 1 means locked, 0 means unlocked

void *access_vault(void *thread_id) {
    int tid = *(int *)thread_id;
    for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
        printf("Thread %d: Attempting to access the vault, attempt %d...\n", tid, attempt + 1);
        
        // Locking the vault
        pthread_mutex_lock(&vault_mutex);

        while (vault_locked) {
            printf("Thread %d: Vault is currently locked. Waiting for access...\n", tid);
            pthread_cond_wait(&vault_cond, &vault_mutex);
        }

        // "Accessing" the vault
        vault_locked = 1; // Locking the vault
        vault_access_count++;
        printf("Thread %d: Access granted! Vault accessed %d times.\n", tid, vault_access_count);
        
        // Simulate time taken to access the vault
        sleep(rand() % 3 + 1);
        
        // Done accessing the vault
        vault_locked = 0; // Unlocking the vault
        printf("Thread %d: Done accessing the vault. Vault is now locked.\n", tid);
        
        // Signal next waiting thread, if any
        pthread_cond_broadcast(&vault_cond);
        pthread_mutex_unlock(&vault_mutex);
        
        // Sleep a while before trying again
        sleep(rand() % 3 + 1);
    }

    printf("Thread %d: Finished all attempts.\n", tid);
    pthread_exit(NULL);
}

int main() {
    // Seed the random number generator for more unpredictable sleep times
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&vault_mutex, NULL);
    pthread_cond_init(&vault_cond, NULL);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, access_vault, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&vault_mutex);
    pthread_cond_destroy(&vault_cond);

    printf("All threads completed. Total vault accesses: %d\n", vault_access_count);
    return 0;
}