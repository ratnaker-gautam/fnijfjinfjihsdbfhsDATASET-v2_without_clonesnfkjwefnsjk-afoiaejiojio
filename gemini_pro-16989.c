//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ACCOUNTS 5
#define NUM_THREADS 100

// Account structure
struct account {
    int balance;
    pthread_mutex_t lock;
};

// Array of accounts
struct account accounts[NUM_ACCOUNTS];

// Thread function
void *thread_function(void *arg) {
    // Get the account number
    int account_num = *(int *)arg;

    // Loop 1000 times
    for (int i = 0; i < 1000; i++) {
        // Lock the account
        pthread_mutex_lock(&accounts[account_num].lock);

        // Get the current balance
        int balance = accounts[account_num].balance;

        // Sleep for a random amount of time
        usleep(rand() % 1000);

        // Add a random amount of money to the account
        accounts[account_num].balance = balance + rand() % 100;

        // Unlock the account
        pthread_mutex_unlock(&accounts[account_num].lock);
    }

    // Return NULL
    return NULL;
}

// Main function
int main() {
    // Initialize the accounts
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].balance = 0;
        pthread_mutex_init(&accounts[i].lock, NULL);
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        // Generate a random account number
        int account_num = rand() % NUM_ACCOUNTS;

        // Create the thread
        pthread_create(&threads[i], NULL, thread_function, &account_num);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final balances
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        printf("Account %d: %d\n", i, accounts[i].balance);
    }

    // Return 0
    return 0;
}