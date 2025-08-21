//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Account data structure
typedef struct account {
    int balance;
    pthread_mutex_t lock;
} account_t;

// Global accounts array
account_t accounts[10];

// Thread function to perform a transaction
void *transaction(void *arg) {
    // Get the account number and amount from the argument
    int account_num = *((int *)arg);
    int amount = *((int *)arg + 1);

    // Lock the account
    pthread_mutex_lock(&accounts[account_num].lock);

    // Perform the transaction
    accounts[account_num].balance += amount;

    // Unlock the account
    pthread_mutex_unlock(&accounts[account_num].lock);

    return NULL;
}

int main() {
    // Initialize the accounts
    for (int i = 0; i < 10; i++) {
        accounts[i].balance = 100;
        pthread_mutex_init(&accounts[i].lock, NULL);
    }

    // Create threads to perform transactions
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        int args[2] = {i, 10};
        pthread_create(&threads[i], NULL, transaction, args);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final balances
    for (int i = 0; i < 10; i++) {
        printf("Account %d: %d\n", i, accounts[i].balance);
    }

    return 0;
}