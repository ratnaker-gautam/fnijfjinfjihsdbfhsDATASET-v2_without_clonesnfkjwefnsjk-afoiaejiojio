//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define INITIAL_BALANCE 1000
#define NUM_OF_USERS 5
#define NUM_OF_TRANSACTIONS 10

// Global variables
int bank_balance = INITIAL_BALANCE;
pthread_mutex_t mutex;

// Function to simulate deposits
void *deposit(void *arg) {
    int user_id = *((int *)arg);
    for (int i = 0; i < NUM_OF_TRANSACTIONS; i++) {
        usleep(rand() % 100000); // Simulate varying deposit times
        pthread_mutex_lock(&mutex);
        int amount = rand() % 100 + 1; // Random deposit amount between 1 and 100
        bank_balance += amount;
        printf("User %d deposited %d. New balance: %d\n", user_id, amount, bank_balance);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

// Function to simulate withdrawals
void *withdraw(void *arg) {
    int user_id = *((int *)arg);
    for (int i = 0; i < NUM_OF_TRANSACTIONS; i++) {
        usleep(rand() % 100000); // Simulate varying withdrawal times
        pthread_mutex_lock(&mutex);
        int amount = rand() % 100 + 1; // Random withdrawal amount between 1 and 100
        if (bank_balance >= amount) {
            bank_balance -= amount;
            printf("User %d withdrew %d. New balance: %d\n", user_id, amount, bank_balance);
        } else {
            printf("User %d attempted to withdraw %d but insufficient funds. Current balance: %d\n", user_id, amount, bank_balance);
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t users[NUM_OF_USERS];
    int user_ids[NUM_OF_USERS];

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    srand(time(NULL)); // Seed the random number generator

    // Create threads for deposit and withdrawal
    for (int i = 0; i < NUM_OF_USERS; i++) {
        user_ids[i] = i + 1; // User ids start from 1
        pthread_create(&users[i], NULL, deposit, &user_ids[i]);
        pthread_create(&users[i], NULL, withdraw, &user_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_OF_USERS; i++) {
        pthread_join(users[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    printf("Final bank balance: %d\n", bank_balance);
    return 0;
}